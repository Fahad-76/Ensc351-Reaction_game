#ifndef _JOYSTICK_H
#define _JOYSTICK_H
#include <stdint.h>

typedef enum {
    DIR_CENTRE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

int joystick_init(const char* device);

void joystick_read(int fd, int* x_val, int* y_val);

Direction joystick_direction(int x_val, int y_val);
void joystick_close(int fd);

#endif
