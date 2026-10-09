#include <stdio.h>
#include "timing.h" //for the now_ns() function
#include "led.h"

//----------------------------------------------------------------------------------------------------------------------
//          LOOP THAT ADDS ALL NUMBERS FROM 1 TO N
//                  GET USER INPUT FOR N
////----------------------------------------------------------------------------------------------------------------------

long long n, sum = 0;

int main(void){
    // Get user input for N
    int isValid = 0; 
    uint64_t start, end;

    while (!isValid){
            printf("\nPlease enter an integer N (100 million and above): ");
            if (scanf("%lld", &n)!= 1){     //Reads n and checks if input is an integer
                printf("\nInput is not an integer\n");
                while (getchar() != '\n');
                continue;
            }
            else if (n < 100000000){        //If n is less than 100 million
                printf("\ninteger N needs to be at least 100 million (100000000)\n");
            }
            else{
                isValid =1;
            }
    }
    printf("\nInput Validated!\n");
    printf("n = %lld\n", n);

    led_init();         // initialises LED

    printf("\nTime started to calculate sum of all numbers from 1 to %lld", n);

    led_on(LED_GREEN);  start = now_ns();         //turns on LED and starts time

    for (int i=1; i<=n; i++){     // loop to calculate every number from n all the way down to 1
        sum+=i;
    }

    end = now_ns();     led_off(LED_GREEN);     //ends time and turn LED off

    printf("\nFinal sum: %lld\n", sum);
    printf("Amount of time taken: %.3f ms for calculation\n\n", (long long)(end-start)/1e6);

    led_cleanup();

    return 0;
}
