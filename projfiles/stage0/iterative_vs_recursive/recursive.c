#include <stdio.h>
#include "../../timing.h" //for the now_ns() function

//----------------------------------------------------------------------------------------------------------------------
//          RECURSIVE FUNCTION TO GET SUM OF NUMBERS FROM
//                      1 TO N MULTIPLE TIMES
////----------------------------------------------------------------------------------------------------------------------

int N, count;
long  sum(int N), final_sum;
uint64_t start, end, full_start, full_end;


long sum(int N){
    long long local_sum;
    if (N > 0){
        local_sum = sum(N-1)+ N;
    }
    else{
        local_sum = 0;
    }
    return local_sum;
}

int main(void){
    
    // (Tentative) Get input for how many times the function loop should run
    count = 10000; //number of times to repeat recursive function

    N = 10000; // calculate sum of all numbers from 1 to N

    full_start = now_ns(); // start time for whole operation

    // for loop
    for (int i=1;i<=count;i++){
        //call recursive function and get the final sum
        final_sum = sum(N);
    }

    full_end = now_ns(); // end time for whole operation
    printf("\n\nTotal time taken to run %d loops: %.3f ms\n", count, (full_end-full_start)/1e6); //get time for whole operation

    return 0;
}
