#include "joystick.h"
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>

static int read_adc_channel(int fd, int ch, uint32_t speed_hz) {
    uint8_t tx[3] = { (uint8_t)(0x06 | ((ch & 0x04) >> 2)),
                      (uint8_t)((ch & 0x03) << 6),
                      0x00 };

    uint8_t rx[3] = { 0 };

    struct spi_ioc_transfer tr = {
            .tx_buf = (unsigned long)tx,
            .rx_buf = (unsigned long)rx,
            .len = 3,
            .speed_hz = speed_hz,
            .bits_per_word = 8,
            .cs_change = 0
            };
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 1) return -1;

    return ((rx[1] & 0x0F) << 8) | rx[2]; // 12-bit result
}


int joystick_init(const char* device) {
    int fd = open(device, O_RDWR);
    if (fd < 0) {
        perror("open SPI device");
        return -1;
    }

    uint8_t mode = 0;
    uint8_t bits = 8;
    uint32_t speed = 250000;

    if (ioctl(fd, SPI_IOC_WR_MODE, &mode) == -1) perror("SPI mode");
    if (ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits) == -1) perror("bits");
    if (ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed) == -1) perror("speed");

    return fd;
}

void joystick_read(int fd, int* x_val, int* y_val) {
    if (!x_val || !y_val) return;

    *x_val = read_adc_channel(fd, 0, 250000);  // X-axis on CH0
    *y_val = read_adc_channel(fd, 1, 250000);  // Y-axis on CH1
}

Direction joystick_direction(int x_val, int y_val){
    int centre = 2048;
    int max = 4096;
    int noise  = 250;
    
    if(x_val > noise && y_val > max - noise)
     // printf("Moving Up   X=%d Y=%d \n" , x_val , y_val);
      return DIR_UP;
    else if(x_val > noise && y_val < noise)
     // printf("Moving Down   X=%d Y=%d \n" , x_val , y_val);
      return DIR_DOWN;
    else if(x_val > max-noise && y_val > centre )
     // printf("Moving Right   X=%d Y=%d \n" , x_val , y_val);
      return DIR_RIGHT;
    else if(x_val < noise && y_val > noise)
      //printf("Moving Left   X=%d Y=%d \n" , x_val , y_val);
      return DIR_LEFT;
    else 
      //printf("Centred  X=%d Y=%d \n" , x_val , y_val);
      return DIR_CENTRE;
}


void close_joystick(int fd){
    close(fd);
}