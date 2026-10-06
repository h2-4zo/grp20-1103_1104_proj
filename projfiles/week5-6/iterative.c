#include <stdio.h>
#include "../timing.h" //for the now_ns() function


//----------------------------------------------------------------------------------------------------------------------
//          ITERATIVE FUNCTION TO GET SUM OF NUMBERS FROM
//                  1 TO 10000 MULTIPLE TIMES
//----------------------------------------------------------------------------------------------------------------------

int N, count;
long sum;
uint64_t start, end, full_start, full_end;


int main(void) {
    count = 20; //number of times to repeat recursive function

    N = 10000; // calculate sum of all numbers from 1 to N

    full_start = now_ns(); // start time for whole operation


    for (int i=1;i<=count;i++){
        start = now_ns(); //start time for loop
        sum = 0;
        // Iterative Function Start ---------------------------------
        for (int l=1; l<=N; l++){
            sum += l;
        }
        // Iterative Function End ---------------------------------
        end = now_ns(); //end time for loop

        printf("\nIterative Sum Loop No. %d: %ld\n", i, sum); //print final sum
        printf("Time taken to complete sum for loop no. %d: %.4f ms\n", i, (end-start)/1e6); //get time for current loop
        // sleep_ms(500);
    }

    full_end = now_ns(); // end time for whole operation

    printf("\n\nTotal time taken to run %d loops: %.3f ms\n", count, (full_end-full_start)/1e6); //get time for whole operation

}