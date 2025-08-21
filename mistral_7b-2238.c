//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <time.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>

#define I2C_ADDR 0x3F
#define BUFFER_SIZE 10

typedef struct {
    int fd;
    unsigned char buffer[BUFFER_SIZE];
} i2c_data;

void signal_handler(int sig) {
    printf("\nExiting...\n");
    i2c_data *data = (i2c_data *) malloc(sizeof(i2c_data));
    if (data->fd > 0) {
        close(data->fd);
    }
    free(data);
    exit(0);
}

i2c_data i2c_init() {
    i2c_data data;
    if ((data.fd = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open i2c bus.");
        exit(1);
    }

    if (ioctl(data.fd, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to connect to the device.");
        exit(1);
    }

    signal(SIGINT, signal_handler);
    return data;
}

void send_command(i2c_data *data, unsigned char command) {
    data->buffer[0] = command;
    if (write(data->fd, data->buffer, 1) != 1) {
        perror("Failed to send command.");
        exit(1);
    }
}

int main() {
    i2c_data data = i2c_init();
    int state = 0;

    while (1) {
        send_command(&data, 0x01);
        usleep(500000); // Delay for 500ms

        if (read(data.fd, data.buffer, 1) != 1) {
            perror("Failed to read status.");
            exit(1);
        }

        state = data.buffer[0] & 0x01;

        printf("Current state: %d\n", state);

        if (state == 0) {
            send_command(&data, 0x02);
            printf("Light turned on.\n");
        } else {
            send_command(&data, 0x03);
            printf("Light turned off.\n");
        }

        usleep(5000000); // Delay for 5 seconds
    }

    return 0;
}