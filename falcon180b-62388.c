//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define BAUD 9600
#define TRUE 1
#define FALSE 0
#define ESC 27

int fd;
struct termios oldtio, newtio;

void setup_serial() {
    fd = open("/dev/ttyS0", O_RDWR | O_NOCTTY);
    if (fd == -1) {
        printf("Error opening serial port\n");
        exit(1);
    }

    if (tcgetattr(fd, &oldtio)!= 0) {
        printf("Error getting serial port attributes\n");
        exit(1);
    }

    newtio = oldtio;
    newtio.c_cflag = BAUD | CS8 | CLOCAL | CREAD;
    newtio.c_iflag = IGNPAR;
    newtio.c_oflag = 0;
    newtio.c_lflag = 0;

    if (tcsetattr(fd, TCSANOW, &newtio)!= 0) {
        printf("Error setting serial port attributes\n");
        exit(1);
    }
}

void send_command(char* command) {
    write(fd, command, strlen(command));
}

int main() {
    setup_serial();

    while (TRUE) {
        char command[100];
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        send_command(command);
    }

    return 0;
}