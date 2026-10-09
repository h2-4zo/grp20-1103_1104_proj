#include <stdio.h>
#include "../../timing.h" //for the now_ns() function
#include "../../led.h"

//----------------------------------------------------------------------------------------------------------------------
//          LOOP THAT ADDS ALL NUMBERS FROM 1 TO N
//                  GET USER INPUT FOR N
////----------------------------------------------------------------------------------------------------------------------

long long n, sum = 0;

int main(void){
    // Get user input for N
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
                isValid =1;
            }
    }
    printf("\nInput Validated!\n");
    printf("n = %lld\n", n);

    led_init();
    start = now_ns();   led_on(LED_GREEN);
    printf("\nTime started to calculate sum of all numbers from 1 to %lld", n);

    while (n>0){
        sum+=n;
        n-=1;
        // printf("\n%lld\n", sum);
    }

    end = now_ns();     led_off(LED_GREEN);
    printf("\nFinal sum: %lld\n", sum);
    printf("Amount of time taken: %.3f ms for calculation\n\n", (end-start)/1e6);

    led_cleanup();

    return 0;
}
