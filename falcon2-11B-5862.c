//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <linux/gpio.h>

#define LED_PIN 17
#define MAX_BRIGHTNESS 100

void init_gpio() {
    int fd;

    fd = open("/sys/class/gpio/export", O_WRONLY);
    if (fd < 0) {
        perror("Failed to open export");
        exit(EXIT_FAILURE);
    }

    if (write(fd, LED_PIN, strlen(LED_PIN))!= strlen(LED_PIN)) {
        perror("Failed to write LED_PIN to export");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

void set_brightness(int brightness) {
    int fd;

    fd = open("/sys/class/gpio/gpio17/value", O_WRONLY);
    if (fd < 0) {
        perror("Failed to open value");
        exit(EXIT_FAILURE);
    }

    if (write(fd, &brightness, sizeof(int))!= sizeof(int)) {
        perror("Failed to write brightness to value");
        exit(EXIT_FAILURE);
    }

    close(fd);
}

void turn_on(void) {
    set_brightness(MAX_BRIGHTNESS);
}

void turn_off(void) {
    set_brightness(0);
}

int main() {
    init_gpio();

    turn_on();
    printf("Light is on.\n");

    turn_off();
    printf("Light is off.\n");

    return 0;
}