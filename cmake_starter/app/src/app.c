#include "led_lights.h"
#include "joystick.h"
#include "game_loop.h"
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Welcome to my Embedded World!\n");
    printf("The following is a Reaction Timer Game which measures "
           "how quick you are to move the joystick when prompted!\n");

    sleep(3);

    int fd = joystick_init("/dev/spidev0.0");
    if (fd < 0) {
        printf("Failed to initialize joystick.\n");
        return -1;
    }

    while (1) {
        reaction_game_loop(fd);
        both_off();
    }
    return 0;
}
