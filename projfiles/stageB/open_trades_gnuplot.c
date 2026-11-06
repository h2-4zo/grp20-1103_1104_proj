#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "open_trades.h"


FILE *plot_file = NULL;


// Open the plotting data file
int plot_init(void)
{
    plot_file = fopen("./files/signals.dat", "w");

    if (plot_file == NULL) {
        perror("./files/signals.dat");
        return 0;
    }

    return 1;
}

// Write one trade's calculated values
void plot_write(long long trade_no,
                double price,
                double sma_short,
                double sma_long,
                int signal)
{
    if (plot_file == NULL)
        return;

    if (trade_no < PLOT_START ||
        trade_no >= PLOT_START + PLOT_COUNT)
        return;

    fprintf(plot_file, "%lld %.8f %.8f %.8f %d\n",
            trade_no, price,
            sma_short, sma_long, signal);
}

// Close the data file and create the graph
int plot_finish(void)
{
    if (plot_file == NULL)
        return 0;

    fclose(plot_file);
    plot_file = NULL;

    FILE *gp = fopen("./files/plot_signals.gp", "w");

    if (gp == NULL) {
        perror("./files/plot_signals.gp");
        return 0;
    }

    fprintf(gp, "set terminal pngcairo size 1400,800\n");
    fprintf(gp, "set output './files/signals.png'\n");
    fprintf(gp, "set title 'Group 20 SMA Crossover Signals'\n");
    fprintf(gp, "set xlabel 'Trade Number'\n");
    fprintf(gp, "set ylabel 'Price (USDT)'\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "set key outside\n");

    fprintf(gp,
        "plot './files/signals.dat' using 1:2 with lines "
        "title 'Price', \\\n"
        "'' using 1:3 with lines "
        "title 'SMA 35', \\\n"
        "'' using 1:4 with lines "
        "title 'SMA 200', \\\n"
        "'' using 1:($5==1?$2:1/0) "
        "with points pt 9 ps 1.5 lc rgb 'green' "
        "title 'BUY', \\\n"
        "'' using 1:($5==-1?$2:1/0) "
        "with points pt 11 ps 1.5 lc rgb 'red' "
        "title 'SELL'\n"
    );

    fclose(gp);
    if (system("gnuplot ./files/plot_signals.gp") != 0) {
        fprintf(stderr, "gnuplot failed. Check that gnuplot is installed.\n");
        return 0;
    }
    puts("Generated signals.dat and signals.png");
    return 1;


    // return system("gnuplot plot_signals.gp") == 0;
}

