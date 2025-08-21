//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BUFFER_SIZE 256
#define GPIO_PATH "/sys/class/gpio/gpio14"
#define LIGHT_PATH "/sys/class/gpio/gpio14/value"

int main(int argc, char *argv[]) {
    struct termios oldtio, newtio;
    int fd, light_fd;
    char buffer[BUFFER_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <light state>\n", argv[0]);
        return 1;
    }

    if (tcgetattr(STDIN_FILENO, &oldtio) < 0) {
        perror("tcgetattr");
        return 1;
    }

    newtio = oldtio;
    newtio.c_iflag &= ~(IXON | IXOFF | IXANY);
    newtio.c_lflag &= ~(ICANON | ECHO);
    newtio.c_cflag &= ~(CSIZE | PARENB);
    newtio.c_cflag |= CS8;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &newtio) < 0) {
        perror("tcsetattr");
        return 1;
    }

    fd = open(GPIO_PATH, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    light_fd = open(LIGHT_PATH, O_WRONLY);
    if (light_fd < 0) {
        perror("open");
        return 1;
    }

    while (1) {
        read(fd, buffer, BUFFER_SIZE);
        printf("Input: %s\n", buffer);

        if (strcmp(buffer, "on") == 0) {
            printf("Turning light on...\n");
            write(light_fd, "1", 1);
        } else if (strcmp(buffer, "off") == 0) {
            printf("Turning light off...\n");
            write(light_fd, "0", 1);
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}