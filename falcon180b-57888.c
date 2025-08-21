//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <pthread.h>

#define BAUDRATE B115200
#define DEVICE "/dev/ttyUSB0"

struct termios options;
int fd;

void init_serial() {
    fd = open(DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error: unable to open %s\n", DEVICE);
        exit(1);
    }

    if (tcgetattr(fd, &options)!= 0) {
        printf("Error: unable to get serial port attributes\n");
        exit(1);
    }

    cfmakeraw(&options);
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    tcsetattr(fd, TCSANOW, &options);
}

void write_serial(char* data) {
    write(fd, data, strlen(data));
}

pthread_t read_thread;

void* read_serial() {
    char buffer[1024];
    while (1) {
        int bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            printf("Error: unable to read from serial port\n");
            exit(1);
        }
        printf("%s", buffer);
    }
    return NULL;
}

int main() {
    init_serial();

    pthread_create(&read_thread, NULL, read_serial, NULL);

    while (1) {
        char input[1024];
        fgets(input, sizeof(input), stdin);
        write_serial(input);
    }

    return 0;
}