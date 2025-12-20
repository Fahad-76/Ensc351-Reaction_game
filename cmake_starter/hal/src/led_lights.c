#include "led_lights.h"
#include <stdio.h>
#include <unistd.h>

FILE *g;
FILE *r;
//paths to the leds brightness settings.
static const char* green_led = "/sys/class/leds/ACT/brightness";
static const char* red_led = "/sys/class/leds/PWR/brightness";


void greenled_on(){
    g = fopen(green_led, "w");
    r = fopen(red_led, "w");

    if (g && r) {
        fprintf(g, "1");
        fprintf(r, "0");
        fclose(g);
        fclose(r);
    }
}

void redled_on(){
    g = fopen(green_led, "w");
    r = fopen(red_led, "w");

    if (g && r) {
        fprintf(g, "0");
        fprintf(r, "1");
        fclose(g);
        fclose(r);
    }
}

void both_off(){
    g = fopen(green_led, "w");
    r = fopen(red_led, "w");

    if (g && r) {
        fprintf(g, "0");
        fprintf(r, "0");
        fclose(g);
        fclose(r);
    }
}
