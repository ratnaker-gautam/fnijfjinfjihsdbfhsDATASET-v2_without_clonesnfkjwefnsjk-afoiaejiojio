//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUD 9600
#define DEVICE "/dev/ttyUSB0"

void setup_serial(int fd) {
    struct termios options;
    tcgetattr(fd, &options);
    cfsetispeed(&options, BAUD);
    cfsetospeed(&options, BAUD);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_iflag = IGNPAR;
    tcsetattr(fd, TCSANOW, &options);
}

void send_command(int fd, char* command) {
    write(fd, command, strlen(command));
    usleep(100000);
}

int main() {
    int fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    setup_serial(fd);

    while (1) {
        char input[100];
        memset(input, 0, 100);
        printf("Enter command: ");
        fgets(input, 100, stdin);

        if (strcmp(input, "takeoff") == 0) {
            send_command(fd, "AT*REF=1,1\r");
        } else if (strcmp(input, "land") == 0) {
            send_command(fd, "AT*REF=0,0\r");
        } else if (strcmp(input, "left") == 0) {
            send_command(fd, "AT*REF=5,0\r");
        } else if (strcmp(input, "right") == 0) {
            send_command(fd, "AT*REF=0,5\r");
        } else if (strcmp(input, "forward") == 0) {
            send_command(fd, "AT*REF=5,5\r");
        } else if (strcmp(input, "backward") == 0) {
            send_command(fd, "AT*REF=0,-5\r");
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}