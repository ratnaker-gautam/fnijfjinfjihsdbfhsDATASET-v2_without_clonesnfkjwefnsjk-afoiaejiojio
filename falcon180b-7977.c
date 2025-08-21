//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <math.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define LED_ON "1"
#define LED_OFF "0"
#define MOTION_ON "1"
#define MOTION_OFF "0"
#define LIGHT_SENSOR_ON "1"
#define LIGHT_SENSOR_OFF "0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        printf("Error opening device %s\n", DEVICE);
        exit(1);
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 5;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        printf("Error setting options\n");
        exit(1);
    }

    while (1) {
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strcmp(buffer, "turn on light") == 0) {
            write(fd, LED_ON, strlen(LED_ON));
        } else if (strcmp(buffer, "turn off light") == 0) {
            write(fd, LED_OFF, strlen(LED_OFF));
        } else if (strcmp(buffer, "enable motion sensor") == 0) {
            write(fd, MOTION_ON, strlen(MOTION_ON));
        } else if (strcmp(buffer, "disable motion sensor") == 0) {
            write(fd, MOTION_OFF, strlen(MOTION_OFF));
        } else if (strcmp(buffer, "enable light sensor") == 0) {
            write(fd, LIGHT_SENSOR_ON, strlen(LIGHT_SENSOR_ON));
        } else if (strcmp(buffer, "disable light sensor") == 0) {
            write(fd, LIGHT_SENSOR_OFF, strlen(LIGHT_SENSOR_OFF));
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}