
#include <stdio.h>
#include <stdint.h>
#include "../../timing.h"  // For now_ns()
#include "../../led.h"

//-----------------------------------------------------
// LOOP THAT ADDS ALL NUMBERS FROM 1 TO N
// GET USER INPUT FOR N
//-----------------------------------------------------
long long n, sum = 0;

int main(void) {

    int isValid = 0;

    uint64_t start, end;

    // Get user input for N
    while (!isValid) {

        printf("\nPlease enter N (100000000): ");

        if (scanf("%lld", &n) != 1) {
            printf("\nInput is not an integer\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF) return 1;
            continue;
        }
        else if (n < 100000000) {
            printf("\nFor this test, N must be 100000000 or more\n");
        }
        else {
            isValid = 1;
        }
    }

    printf("\nInput Validated!\n");
    printf("n = %lld\n", n);

    // Initialise LED
    led_init();

    printf("\nStarting summation from 1 to %lld\n", n);

    // Turn LED ON before timing
    led_on(LED_GREEN);

    // Start timing
    start = now_ns();

    // Calculate sum
    for (long long i = 1; i <= n; i++) {
        sum += i;
    }

    // End timing
    end = now_ns();

    // Turn LED OFF
    led_off(LED_GREEN);

    // Display results
    printf("\nFinal sum: %lld\n", sum);

    printf("Execution time: %llu ns\n",
       (unsigned long long)(end - start));

    printf("Execution time: %.6f ms\n",
       (end - start) / 1000000.0);

    // Clean up LED
    led_cleanup();

    return 0;
}
