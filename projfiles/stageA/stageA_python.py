#!/usr/bin/env python3
"""
Stage A in Python (pure-Python loop vs NumPy), mirroring stageA.c.

Same logic as the C code:
  1) VWAP from two running sums (sum p*q, sum q)
  2) one-second OHLC bars (second = time_us // 1,000,000)
  3) short and long SMA over circular windows of the most recent prices
  4) BUY when short SMA crosses above long SMA, SELL when it crosses below:
        d = short_sma - long_sma
        BUY  if prev_d <= 0 and d > 0
        SELL if prev_d >= 0 and d < 0
     first possible signal is at trade N_long + 1 (1-based)

To avoid floating-point rounding in the crossover test, prices are stored as
integer cents (price x 100), the same idea as fastestversion.c, and
    d = short_sum * LONG - long_sum * SHORT      (same sign as short_sma - long_sma)

Usage:
    python3 stageA_python.py ../csv_files/test20_grp20.csv 3 5 1 --table
    python3 stageA_python.py ../csv_files/stress_full.csv 35 200 5
Arguments: csv  [SHORT=35]  [LONG=200]  [RUNS=5]
Flags:     --table        print the per-trade table (use only for small files)
           --skip-python  skip the pure-Python loop (much slower than NumPy)

CSV columns used (0-based): 1 = price, 2 = qty, 4 = time in microseconds.
Needs: numpy (pandas is used for fast loading if it is installed).
"""
import argparse
import statistics
import sys
import time

import numpy as np

SCALE = 100  # price x 100 -> integer cents


# --------------------------------------------------------------------------
# Loading
# --------------------------------------------------------------------------
def load_csv(path):
    """Return (price_cents int64, qty float64, ts_us int64) as NumPy arrays."""
    try:
        import pandas as pd
        df = pd.read_csv(path, header=None, usecols=[1, 2, 4])
        df = df.apply(pd.to_numeric, errors="coerce").dropna()  # drops a header row
        price = df[1].to_numpy(dtype=np.float64)
        qty = df[2].to_numpy(dtype=np.float64)
        ts = df[4].to_numpy(dtype=np.int64)
    except ImportError:
        try:
            data = np.loadtxt(path, delimiter=",", usecols=(1, 2, 4), ndmin=2)
        except ValueError:
            data = np.loadtxt(path, delimiter=",", usecols=(1, 2, 4), ndmin=2,
                              skiprows=1)
        price, qty, ts = data[:, 0], data[:, 1], data[:, 2].astype(np.int64)

    price_fp = np.rint(price * SCALE).astype(np.int64)
    if len(price) and np.max(np.abs(price * SCALE - price_fp)) > 1e-6:
        print("WARNING: some prices have more than 2 decimals; they were "
              "rounded to cents, so results may differ slightly from C.",
              file=sys.stderr)
    return price_fp, qty, ts


# --------------------------------------------------------------------------
# Pure Python Stage A: one trade at a time, like the C while-loop
# --------------------------------------------------------------------------
def run_python(prices, qtys, stamps, short_w, long_w):
    n = len(prices)
    short_buf = [0] * short_w            # circular windows of recent prices
    long_buf = [0] * long_w
    short_sum = long_sum = 0             # running sums (add new, drop oldest)

    pq_sum = q_sum = 0.0                 # VWAP running sums
    vwap_checksum = 0.0

    buys = sells = 0
    prev_d = 0
    has_prev = False

    cur_sec = -1                         # one-second OHLC state
    o = h = l = c = 0.0
    cnt = 0
    num_bars = 0
    ohlc_checksum = 0.0

    for i in range(n):
        p_fp = prices[i]
        q = qtys[i]
        p = p_fp / SCALE

        pq_sum += p * q                  # VWAP
        q_sum += q
        vwap_checksum += pq_sum / q_sum

        sec = stamps[i] // 1000000       # OHLC
        if cnt > 0 and sec == cur_sec:
            if p > h:
                h = p
            if p < l:
                l = p
            c = p
            cnt += 1
        else:
            if cnt > 0:
                num_bars += 1
                ohlc_checksum += o + h + l + c
            cur_sec = sec
            o = h = l = c = p
            cnt = 1

        j = i % short_w                  # SMA: circular buffer + running sum
        short_sum += p_fp - short_buf[j]
        short_buf[j] = p_fp
        j = i % long_w
        long_sum += p_fp - long_buf[j]
        long_buf[j] = p_fp

        if i + 1 >= long_w:              # crossover signal
            d = short_sum * long_w - long_sum * short_w
            if has_prev:
                if prev_d <= 0 and d > 0:
                    buys += 1
                elif prev_d >= 0 and d < 0:
                    sells += 1
            prev_d = d
            has_prev = True

    if cnt > 0:                          # final bar
        num_bars += 1
        ohlc_checksum += o + h + l + c

    return dict(trades=n, buys=buys, sells=sells,
                final_vwap=(pq_sum / q_sum if q_sum > 0 else 0.0),
                vwap_checksum=vwap_checksum, bars=num_bars,
                ohlc_checksum=ohlc_checksum)


# --------------------------------------------------------------------------
# NumPy Stage A: whole-array operations, no Python loop over trades
# --------------------------------------------------------------------------
def run_numpy(price_fp, qty, ts, short_w, long_w, detail=False):
    n = len(price_fp)
    price = price_fp / SCALE

    # 1) VWAP: running sums become cumulative sums, then one division
    pq_cum = np.cumsum(price * qty)
    q_cum = np.cumsum(qty)
    vwap = pq_cum / q_cum

    # 3) SMA window sums from one cumulative sum:
    #    sum of last w prices ending at trade i = cs[i+1] - cs[i+1-w]
    cs = np.concatenate(([0], np.cumsum(price_fp)))
    short_full = cs[short_w:] - cs[:-short_w]    # entry j is trade i = j+short_w-1
    long_full = cs[long_w:] - cs[:-long_w]       # entry j is trade i = j+long_w-1

    # 4) d for every trade from index long_w-1 onward (both windows full)
    buys = sells = 0
    sig = np.zeros(n, dtype=np.int8)
    if n >= long_w:
        d = short_full[long_w - short_w:] * long_w - long_full * short_w
        prev, cur = d[:-1], d[1:]
        buy_mask = (prev <= 0) & (cur > 0)
        sell_mask = (prev >= 0) & (cur < 0)
        buys = int(np.count_nonzero(buy_mask))
        sells = int(np.count_nonzero(sell_mask))
        sig[long_w:][buy_mask] = 1               # signal at trade index long_w + k
        sig[long_w:][sell_mask] = -1

    # 2) OHLC: a new bar starts wherever the whole second changes
    sec = ts // 1000000
    starts = np.concatenate(([0], np.flatnonzero(np.diff(sec) != 0) + 1))
    ends = np.concatenate((starts[1:] - 1, [n - 1]))
    o = price[starts]
    c = price[ends]
    h = np.maximum.reduceat(price, starts)
    l = np.minimum.reduceat(price, starts)
    ohlc_checksum = float(o.sum() + h.sum() + l.sum() + c.sum())

    res = dict(trades=n, buys=buys, sells=sells,
               final_vwap=float(pq_cum[-1] / q_cum[-1]),
               vwap_checksum=float(vwap.sum()), bars=len(starts),
               ohlc_checksum=ohlc_checksum)
    if detail:                                   # only for the printed table
        short_sma = np.zeros(n)
        long_sma = np.zeros(n)
        short_sma[short_w - 1:] = short_full / (SCALE * short_w)
        long_sma[long_w - 1:] = long_full / (SCALE * long_w)
        res.update(price=price, qty=qty, vwap=vwap, short_sma=short_sma,
                   long_sma=long_sma, sig=sig,
                   bars_table=(sec[starts], o, h, l, c, np.diff(
                       np.concatenate((starts, [n])))))
    return res


# --------------------------------------------------------------------------
# Output
# --------------------------------------------------------------------------
def print_table(r):
    print("%-8s %16s %16s %16s %16s %16s %-6s" % (
        "trade", "price", "qty", "VWAP", "SMA_short", "SMA_long", "signal"))
    names = {1: "BUY", -1: "SELL", 0: " "}
    for i in range(r["trades"]):
        print("%-8d %16.8f %16.8f %16.8f %16.8f %16.8f %-6s" % (
            i + 1, r["price"][i], r["qty"][i], r["vwap"][i],
            r["short_sma"][i], r["long_sma"][i], names[int(r["sig"][i])]))
    print("\nOne-second OHLC bars (second = time / 1,000,000)")
    print("%-12s %-15s %-15s %-15s %-15s %s" % (
        "second", "open", "high", "low", "close", "trades"))
    for s, o, h, l, c, k in zip(*r["bars_table"]):
        print("%-12d %-15.8f %-15.8f %-15.8f %-15.8f %d" % (s, o, h, l, c, k))


def report(name, comp_s, r):
    n = r["trades"]
    print(f"\n=== {name} ===")
    print(f"Processed Trades : {n}")
    print(f"BUY Signals      : {r['buys']}")
    print(f"SELL Signals     : {r['sells']}")
    print(f"Final VWAP       : {r['final_vwap']:.8f}")
    print(f"VWAP Checksum    : {r['vwap_checksum']:.8f}")
    print(f"Total OHLC Bars  : {r['bars']}")
    print(f"OHLC Checksum    : {r['ohlc_checksum']:.8f}")
    print(f"Compute (median) : {comp_s * 1000:.3f} ms")
    print(f"Time per trade   : {comp_s * 1e9 / n:.1f} ns")
    print(f"Throughput       : {n / comp_s:,.0f} trades/s")


def time_runs(fn, args, runs):
    """Run fn(*args) `runs` times; return (median seconds, last result)."""
    times, result = [], None
    for _ in range(runs):
        t0 = time.perf_counter_ns()
        result = fn(*args)
        times.append((time.perf_counter_ns() - t0) / 1e9)
    return statistics.median(times), result


def main():
    ap = argparse.ArgumentParser(description="Stage A in Python / NumPy")
    ap.add_argument("csv")
    ap.add_argument("short", nargs="?", type=int, default=35)
    ap.add_argument("long", nargs="?", type=int, default=200)
    ap.add_argument("runs", nargs="?", type=int, default=5)
    ap.add_argument("--table", action="store_true")
    ap.add_argument("--skip-python", action="store_true")
    a = ap.parse_args()

    t0 = time.perf_counter()
    price_fp, qty, ts = load_csv(a.csv)
    print(f"Loaded {len(price_fp)} trades in {time.perf_counter() - t0:.3f} s "
          f"(not included in the compute times below)")

    if a.table:
        print_table(run_numpy(price_fp, qty, ts, a.short, a.long, detail=True))

    comp_np, res_np = time_runs(run_numpy, (price_fp, qty, ts, a.short, a.long),
                                a.runs)
    report("NumPy", comp_np, res_np)

    if not a.skip_python:
        lists = (price_fp.tolist(), qty.tolist(), ts.tolist())
        comp_py, res_py = time_runs(run_python,
                                    lists + (a.short, a.long), a.runs)
        report("Pure Python", comp_py, res_py)
        print(f"\nNumPy is {comp_py / comp_np:.1f}x faster than the pure Python loop")
        ok = (res_py["buys"] == res_np["buys"]
              and res_py["sells"] == res_np["sells"]
              and res_py["bars"] == res_np["bars"]
              and abs(res_py["vwap_checksum"] - res_np["vwap_checksum"])
              <= 1e-9 * abs(res_py["vwap_checksum"]))
        print("Pure Python and NumPy agree:", "YES" if ok else "NO - investigate")
    return 0


if __name__ == "__main__":
    sys.exit(main())
