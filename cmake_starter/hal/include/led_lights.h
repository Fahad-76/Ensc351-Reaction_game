
#ifndef _LED_H
#define _LED_H

#include<stdio.h>

//file pointers
extern FILE *g;
extern FILE *r;

//define 3 functions for the leds
void greenled_on(void);
void redled_on(void);
void both_off(void);

#endif

