//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <string.h>
#include <pthread.h>

#define MAX_LENGTH 16
#define LED_CONTROL_PATH "/sys/class/leds/beaglebone:green:usr1/brightness"

void turn_off_led() {
    char buffer[MAX_LENGTH];
    int i;

    for (i = 0; i < MAX_LENGTH; i++) {
        buffer[i] = '0';
    }

    int fd = open(LED_CONTROL_PATH, O_WRONLY);
    if (fd == -1) {
        perror("Failed to open LED control file");
        exit(1);
    }

    write(fd, buffer, MAX_LENGTH);
    close(fd);
}

int main() {
    char buffer[MAX_LENGTH];
    int i;

    for (i = 0; i < MAX_LENGTH; i++) {
        buffer[i] = '0';
    }

    int fd = open(LED_CONTROL_PATH, O_WRONLY);
    if (fd == -1) {
        perror("Failed to open LED control file");
        exit(1);
    }

    write(fd, buffer, MAX_LENGTH);
    close(fd);

    return 0;
}