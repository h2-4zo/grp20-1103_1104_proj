/* led_test.c */
#include <unistd.h>
#include "led.h"
int main(void) {
    led_init();                      sleep(2);   /* expect: blank */
    led_on(LED_GREEN);               sleep(2);   /* expect: green */
    led_off(LED_GREEN);
    led_on(LED_RED);                 sleep(2);   /* expect: red   */
    led_off(LED_RED);                sleep(2);   /* expect: blank */
    led_cleanup();
    return 0;
}