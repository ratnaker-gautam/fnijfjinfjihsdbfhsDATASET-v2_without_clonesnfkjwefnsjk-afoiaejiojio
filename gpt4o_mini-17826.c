//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>

#define BAUDRATE B9600
#define SERIALDEV "/dev/ttyUSB0"
#define BUFFER_SIZE 256

pthread_t droneThread;
volatile int stopProgram = 0;

void *droneControl(void *arg) {
    int fd;
    struct termios options;
    char buffer[BUFFER_SIZE];
    
    fd = open(SERIALDEV, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Unable to open Serial Port");
        return NULL;
    }
    
    // Configure Serial Port
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB;
    options.c_cflag &= ~CSTOPB;
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;
    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    options.c_oflag &= ~OPOST;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;
    tcsetattr(fd, TCSANOW, &options);
    
    printf("Drone control thread started. Use 'w', 'a', 's', 'd', and 'q' to control the drone.\n");

    while (!stopProgram) {
        ssize_t n = read(fd, buffer, 1);
        if (n > 0) {
            if (buffer[0] == 'q') {
                printf("Quitting drone control...\n");
                stopProgram = 1;
                break;
            }
            else if (buffer[0] == 'w') {
                write(fd, "MOVE_UP\n", 8);
            } else if (buffer[0] == 's') {
                write(fd, "MOVE_DOWN\n", 10);
            } else if (buffer[0] == 'a') {
                write(fd, "MOVE_LEFT\n", 10);
            } else if (buffer[0] == 'd') {
                write(fd, "MOVE_RIGHT\n", 11);
            } else if (buffer[0] == 'f') {
                write(fd, "FORWARD\n", 8);
            } else if (buffer[0] == 'b') {
                write(fd, "BACKWARD\n", 9);
            } else if (buffer[0] == 'r') {
                write(fd, "ROTATE_RIGHT\n", 13);
            } else if (buffer[0] == 'l') {
                write(fd, "ROTATE_LEFT\n", 12);
            } else {
                printf("Invalid command: %c\n", buffer[0]);
            }
        }
        usleep(100000); // 100ms delay
    }

    close(fd);
    return NULL;
}

int main() {
    char command;

    // Start Drone Control Thread
    if (pthread_create(&droneThread, NULL, droneControl, NULL) != 0) {
        perror("Failed to create drone control thread");
        return EXIT_FAILURE;
    }

    // Main loop to keep receiving user input
    while (1) {
        printf("Enter command (w/a/s/d/f/b/r/l) or 'q' to quit: ");
        command = getchar();
        getchar(); // consume newline
        if (command == 'q') {
            stopProgram = 1; // signal thread to stop
            break;
        }
        if (strchr("wasdfbrl", command) == NULL) {
            printf("Invalid input! Please use 'w', 'a', 's', 'd', 'f', 'b', 'r', 'l' or 'q'.\n");
        }
    }

    pthread_join(droneThread, NULL);
    printf("Drone remote control program terminated.\n");
    return EXIT_SUCCESS;
}