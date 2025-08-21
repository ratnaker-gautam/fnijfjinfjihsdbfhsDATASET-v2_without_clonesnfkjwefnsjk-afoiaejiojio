//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <pthread.h>
#include <signal.h>

#define DEVICE "/dev/ttyUSB0"
#define BUF_SIZE 256

int keepRunning = 1;

void handle_sigint(int sig) {
    keepRunning = 0;
}

void *readInput(void *arg) {
    int fd = *(int *)arg;
    char input[BUF_SIZE];

    while (keepRunning) {
        printf("Enter command (takeoff, land, forward, back, left, right, stop): ");
        fgets(input, BUF_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        write(fd, input, strlen(input));
    }
    return NULL;
}

void configureSerialPort(int fd) {
    struct termios options;
    tcgetattr(fd, &options);
    options.c_cflag = B9600 | CS8 | CLOCAL | CREAD; // Baud rate and character size
    options.c_iflag = IGNPAR; // Ignore framing errors
    options.c_oflag = 0;
    options.c_lflag = 0;

    // Set the serial port attributes
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &options);
}

void initDroneControl() {
    int fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Failed to open the device");
        exit(EXIT_FAILURE);
    }

    configureSerialPort(fd);

    pthread_t inputThread;
    pthread_create(&inputThread, NULL, readInput, &fd);

    while (keepRunning) {
        char buffer[BUF_SIZE];
        int n = read(fd, buffer, sizeof(buffer) - 1);
        if (n > 0) {
            buffer[n] = '\0'; // Null terminate the buffer
            printf("Drone Feedback: %s\n", buffer);
        }
        usleep(50000); // Polling delay
    }

    pthread_cancel(inputThread);
    pthread_join(inputThread, NULL);
    close(fd);
}

int main() {
    signal(SIGINT, handle_sigint);
    printf("Welcome to the Drone Remote Control System.\n");
    printf("Please ensure the drone is powered on and ready.\n");

    initDroneControl();

    printf("Exiting Drone Control System...\n");
    return 0;
}