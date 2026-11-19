#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "timing.h"
// #include "led_updated.h"
#include "led_mainboard.h"
#include "open_trades_fp.h"
#include "rivalbot.h"
#include "replay.h"



// --------------------TEST3000 VALUES------------------------------------------------------

//dev_1M uses SMA windows of 35 and 200
#define SHORT_WINDOW 35
#define LONG_WINDOW 200

#define FILE_NAME "../csv_files/stress_full.csv"
// #define FILE_NAME "../csv_files/dev_1M_grp20.csv"
// #define FILE_NAME "../csv_files/test20_grp20.csv"

Trade *trades = NULL;

// --------------------------------------------------------------------------

// #define MAX_BARS 90000          /* a day has at most 86,400 one-second bars */


// --------------------------------------------------------------------------

static double my_atof(const char *p)
{
    long long mant = 0;
    int decimals = 0, seen_dot = 0;
    while (*p) {
        if (*p == '.') seen_dot = 1;
        else { mant = mant * 10 + (*p - '0'); if (seen_dot) decimals++; }
        p++;
    }
    static const double pow10_tab[] = {1,1e1,1e2,1e3,1e4,1e5,1e6,1e7,1e8,1e9};
    return (double)mant / pow10_tab[decimals];
}

static long long my_atoll(const char *p)
{
    long long v = 0;
    while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); p++; }
    return v;
}

static long long my_atofixed(const char *p)
{
    long long whole = 0, frac = 0;
    int decimals = 0;
    while (*p >= '0' && *p <= '9') { whole = whole * 10 + (*p - '0'); p++; }
    if (*p == '.') {
        p++;
        while (decimals < 2 && *p >= '0' && *p <= '9') { frac = frac * 10 + (*p - '0'); decimals++; p++; }
    }
    while (decimals++ < 2) frac *= 10;
    return whole * PRICE_SCALE + frac;
}

static char *next_field(char **save)
{
    char *p = *save;
    if (p == NULL) return NULL;
    while (*p == ',' || *p == '\n') p++;
    if (*p == '\0') { *save = NULL; return NULL; }
    char *tok = p;
    while (*p && *p != ',' && *p != '\n') p++;
    if (*p) { *p = '\0'; *save = p + 1; } else *save = NULL;
    return tok;
}


int read_trades(FILE *fp, Trade *tr){
    char line[256];
    
    while (fgets(line, sizeof line, fp) !=NULL){    // check whether line is null

        char *save = line;
        char *tok;
        int field = 1;
        while ((tok = next_field(&save)) != NULL){


            if (field == 2){tr->price = my_atofixed(tok);}     //price
            else if (field == 3){tr->qty = my_atof(tok);}  //qty
            else if (field == 5){tr->ts = my_atoll(tok);}  //time

            else if (field == 6){tr->is_buy = (tok[0] == 'F' || tok[0] == 'f') ? 1 : 0;}  //is_buy
            field++;
            
        }
        return 1;
    }
    return 0;
}


// --------------------------------------------------------------------------


int main(int argc, char *argv[])
{
    // uint64_t start_time, end_time;

    // open_trades(FILE_NAME);     // OLD CODE

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL){perror(FILE_NAME); return 1;}

    // Count lines so we know how many trades to allocate
    size_t n_lines = 0;
    char buf[256];
    while (fgets(buf, sizeof buf, fp) != NULL) n_lines++;
    rewind(fp);

    trades = calloc(n_lines, sizeof(Trade));
    if (trades == NULL) { perror("calloc"); fclose(fp); return 1; }

    // VWAP calculation variables
    double current_vwap;
    double vwap_checksum=0;

    //VWAP sum of pq and sum of q
    double pq_sum = 0, q_sum = 0;

    // Number of trades processed
    size_t total_trades = 0;


    // Running sums
    long long short_sum = 0.0, long_sum = 0.0;

    // Previous crossover difference (signed), for BUY/SELL detection
    long long prev_d = 0;
    int has_prev_d = 0;

    // Circular arrays for storing recent prices
    long long short_prices[SHORT_WINDOW] = {0}, long_prices[LONG_WINDOW] = {0};
  

    while (total_trades < MAX_TRADES && read_trades(fp, &trades[total_trades])){
        total_trades++;

    }
    fclose(fp);

    // start time
    // start_time = now_ns(); 

    rival_init(200000);  // before the timed loop (about 20,000 signals expected)

    double speed = (argc > 1) ? atof(argv[1]) : 1000.0;
    time_t start_at = (argc > 2) ? (time_t)atoll(argv[2]) : 0;
    if (start_at) {struct timespec ts;do { clock_gettime(CLOCK_REALTIME,&ts);} while (ts.tv_sec < start_at);}
    int use_led = (argc> 3) ? atoi(argv[3]) : 0;

    replay_run(trades, total_trades, SHORT_WINDOW, LONG_WINDOW, speed, 0, "FAST_RACE", 0, /*slow*/0, /*led*/use_led);

    free(trades);
    trades = NULL;


    return 0;

}