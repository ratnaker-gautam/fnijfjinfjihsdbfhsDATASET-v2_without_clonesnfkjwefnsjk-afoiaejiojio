//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyS0"
#define MAX_FRAME_SIZE 512

// Function prototypes
void init_serial(int);
int send_frame(int, char *, int);
int receive_frame(int, char *, int);
void close_serial(int);

// Global variables
int serial_fd;
char serial_buffer[MAX_FRAME_SIZE];

int main() {
    int i, bytes_received;
    char frame[MAX_FRAME_SIZE];

    serial_fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serial_fd == -1) {
        printf("Error opening serial port %s\n", DEVICE);
        exit(1);
    }

    init_serial(serial_fd);

    while (1) {
        printf("Enter command (0-9): ");
        scanf("%d", &i);

        sprintf(frame, "CMD%d\r", i);
        send_frame(serial_fd, frame, strlen(frame));

        bytes_received = receive_frame(serial_fd, serial_buffer, MAX_FRAME_SIZE);
        serial_buffer[bytes_received] = '\0';
        printf("Received: %s\n", serial_buffer);
    }

    close_serial(serial_fd);
    return 0;
}

void init_serial(int fd) {
    struct termios options;

    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(PARENB | CSTOPB | CSIZE);
    options.c_cflag |= CS8;

    options.c_iflag &= ~(IXON | IXOFF | IXANY);
    options.c_oflag &= ~(OPOST);

    tcsetattr(fd, TCSANOW, &options);
}

int send_frame(int fd, char *frame, int length) {
    return write(fd, frame, length);
}

int receive_frame(int fd, char *buffer, int max_size) {
    int bytes_received = 0;
    fd_set readfds;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    select(fd + 1, &readfds, NULL, NULL, NULL);

    if (FD_ISSET(fd, &readfds)) {
        bytes_received = read(fd, buffer, max_size);
    }

    return bytes_received;
}

void close_serial(int fd) {
    close(fd);
}