#include <stdio.h>
#include <stdint.h>
#include "../../timing.h" //for the now_ns() function
#include "../../led.h"

//----------------------------------------------------------------------------------------------------------------------
//          LOOP THAT ADDS ALL NUMBERS FROM 1 TO N
//                  GET USER INPUT FOR N
////----------------------------------------------------------------------------------------------------------------------


int main(void){
    long long n, sum = 0;
    int isValid = 0; // false
    uint64_t start, end;

    while (!isValid){
            printf("\nPlease enter an integer N (100 million and above): ");
            if (scanf("%lld", &n)!= 1){ // while &n not an integer (0 = False, 1 = True)
                printf("\nInput is not an integer\n");
                while (getchar() != '\n');
                continue;
            }
            else if (n < 100000000){ // 100 million
                printf("\ninteger N needs to be at least 100 million (100000000)\n");
            }
            else{
                isValid = 1;
            }
    }
    printf("\nInput Validated!\n");
    printf("n = %lld\n", n);

    led_init();

    // print message before starting the timer and turning on the LED
    printf("\nTime started to calculate sum of all numbers from 1 to %lld", n);

    // start time recorded before LED turns on
    start = now_ns();
    led_on(LED_GREEN);   

    for (long long i = 1; i <= n; i++){ // loop to calculate every number from 1 to n
        sum+=i;
    }

    // take end timestamp before turning off the LED or doing printf
    end = now_ns();     
    led_off(LED_GREEN);

    printf("\nFinal sum: %lld\n", sum);
    printf("Amount of time taken: %.3f ms for calculation\n\n", (long long)(end-start) / 1e6);

    led_cleanup();

    return 0;
}