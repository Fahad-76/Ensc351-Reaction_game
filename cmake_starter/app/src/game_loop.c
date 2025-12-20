#include "game_loop.h"
#include "led_lights.h"
#include "joystick.h"
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <sys/time.h>
#include <time.h>

void reaction_game_loop(int joystick_fd) {
    static double best_time = 99999.0; 

    printf("Get Ready...\n");

   // Flash LEDs four times 
    for (int i = 0; i < 4; i++) {
        greenled_on();
        usleep(250000);
        both_off();
        redled_on();
        usleep(250000);
        both_off();
    }

    //Ensure joystick is centered 
    int x_val, y_val;
    Direction dir;
    joystick_read(joystick_fd, &x_val, &y_val);
    dir = joystick_direction(x_val, y_val);

    if (dir == DIR_UP || dir == DIR_DOWN) {
        printf("Please let go of joystick!\n");
        do {
            joystick_read(joystick_fd, &x_val, &y_val);
            dir = joystick_direction(x_val, y_val);
            usleep(10000);
        } while (dir == DIR_UP || dir == DIR_DOWN);
    }

    //random 0.5-3secs
    int delay = (rand() % 2500 + 500) * 1000; 
    usleep(delay);
    
    //too soon check
    joystick_read(joystick_fd, &x_val, &y_val);
    dir = joystick_direction(x_val, y_val);
    if (dir == DIR_UP || dir == DIR_DOWN) {
        printf("Too soon!\n\n");
        return;
    }

    //random direction 
    Direction target_dir = (rand() % 2 == 0) ? DIR_UP : DIR_DOWN;
    if (target_dir == DIR_UP) {
        printf("MOVE UP NOW!\n");
        greenled_on();
    } else {
        printf("MOVE DOWN NOW!\n");
        redled_on();
    }

    // reaction time
    struct timeval start, end;
    gettimeofday(&start, NULL);

    Direction user_dir = DIR_CENTRE;
    double elapsed_time = 0.0;

    while (user_dir == DIR_CENTRE) {
        joystick_read(joystick_fd, &x_val, &y_val);
        user_dir = joystick_direction(x_val, y_val);
        gettimeofday(&end, NULL);

        elapsed_time = (end.tv_sec - start.tv_sec) * 1000.0 +
                       (end.tv_usec - start.tv_usec) / 1000.0;

        if (elapsed_time > 5000) {
            printf("No input within 5 seconds. Exiting game!\n");
            both_off();
            exit(0);
        }
        usleep(1000);
    }

    both_off();

    //time analysis
    if (user_dir == target_dir) {
        printf("Correct!\n");
        printf("Your reaction time was: %.2f ms\n", elapsed_time);
        if (elapsed_time < best_time) {
            best_time = elapsed_time;
            printf("New Fastest Time!: %.2f ms \n", best_time);
        } else {
            printf("Fastest time so far: %.2f ms\n", best_time);
        }

        for (int i = 0; i < 5; i++) {
            greenled_on();
            usleep(100000);
            both_off();
            usleep(100000);
        }
    }
    else if (user_dir == DIR_LEFT || user_dir == DIR_RIGHT) {
        printf("User decided to quit the game.\n");
        both_off();
        exit(0);
    }
    else {
        printf("Incorrect!\n");
        for (int i = 0; i < 5; i++) {
            redled_on();
            usleep(100000);
            both_off();
            usleep(100000);
        }
    }
    do {
        joystick_read(joystick_fd, &x_val, &y_val);
        dir = joystick_direction(x_val, y_val);
        usleep(10000);
    } while (dir != DIR_CENTRE);

    sleep(1);
}
