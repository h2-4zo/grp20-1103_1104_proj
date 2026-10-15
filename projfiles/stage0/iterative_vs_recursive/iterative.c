#include <stdio.h>
#include "../../timing.h" //for the now_ns() function


//----------------------------------------------------------------------------------------------------------------------
//          ITERATIVE FUNCTION TO GET SUM OF NUMBERS FROM
//                  1 TO 10000 MULTIPLE TIMES
//----------------------------------------------------------------------------------------------------------------------

int N, count;
long sum;
uint64_t start, end, full_start, full_end;


int main(void) {
    count = 10000; //number of times to repeat recursive function

    N = 10000; // calculate sum of all numbers from 1 to N

    full_start = now_ns(); // start time for whole operation

    for (int i=1;i<=count;i++){
        sum = 0;
        // Iterative Function Start ---------------------------------
        for (int l=1; l<=N; l++){
            sum += l;
        }
        // Iterative Function End ---------------------------------
    }

    full_end = now_ns(); // end time for whole operation

    printf("\n\nTotal time taken to run %d loops: %.3f ms\n", count, (full_end-full_start)/1e6); //get time for whole operation

}