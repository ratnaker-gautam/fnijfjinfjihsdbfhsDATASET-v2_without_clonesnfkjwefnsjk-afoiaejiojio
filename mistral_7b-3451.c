//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <math.h>

#define SAMPLE_RATE 1000
#define FILTER_LENGTH 5
#define BUFFER_SIZE (FILTER_LENGTH + 1)

volatile sig_atomic_t running = 1;
int fd;
float buffer[BUFFER_SIZE];
float moving_avg[FILTER_LENGTH];

void sigint_handler(int signum) {
    running = 0;
}

void read_analog_input() {
    int samples_read = read(fd, buffer, sizeof(buffer));
    if (samples_read < 0) {
        perror("Error reading analog input");
        running = 0;
        exit(EXIT_FAILURE);
    }

    // Store the latest sample in the buffer
    buffer[BUFFER_SIZE - 1] = buffer[0];

    // Update the moving average
    for (int i = 0; i < FILTER_LENGTH; i++) {
        moving_avg[i] = moving_avg[i] * (1.0f - 0.2f) + buffer[i + 1] * 0.2f;
    }
    moving_avg[FILTER_LENGTH - 1] = buffer[BUFFER_SIZE - 1];
}

int main() {
    signal(SIGINT, sigint_handler);

    // Open the analog input device
    if ((fd = open("/dev/input/event0", O_RDONLY | O_NONBLOCK)) < 0) {
        perror("Error opening analog input device");
        exit(EXIT_FAILURE);
    }

    // Initialize the moving average filter
    for (int i = 0; i < FILTER_LENGTH; i++) {
        moving_avg[i] = 0.0f;
    }

    printf("Starting moving average filter...\n");

    while (running) {
        read_analog_input();
        usleep(1000000 / SAMPLE_RATE);
    }

    close(fd);
    exit(EXIT_SUCCESS);
}