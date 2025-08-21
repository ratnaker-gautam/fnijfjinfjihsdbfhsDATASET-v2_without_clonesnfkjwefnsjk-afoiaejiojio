//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <errno.h>

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 10

#define RED_LIGHT_GPIO 4
#define YELLOW_LIGHT_GPIO 17
#define GREEN_LIGHT_GPIO 27

#define GPIO_SYSFS_PATH "/sys/class/gpio"

// Function to set the GPIO pin to output mode
int set_gpio_output(int gpio) {
    int fd;
    char path[256];

    snprintf(path, sizeof(path), "%s/gpio%d/direction", GPIO_SYSFS_PATH, gpio);

    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    if (write(fd, "out", 3) != 3) {
        perror("write");
        close(fd);
        return -1;
    }

    close(fd);

    return 0;
}

// Function to set the GPIO pin to input mode
int set_gpio_input(int gpio) {
    int fd;
    char path[256];

    snprintf(path, sizeof(path), "%s/gpio%d/direction", GPIO_SYSFS_PATH, gpio);

    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    if (write(fd, "in", 2) != 2) {
        perror("write");
        close(fd);
        return -1;
    }

    close(fd);

    return 0;
}

// Function to set the GPIO pin to high
int set_gpio_high(int gpio) {
    int fd;
    char path[256];

    snprintf(path, sizeof(path), "%s/gpio%d/value", GPIO_SYSFS_PATH, gpio);

    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    if (write(fd, "1", 1) != 1) {
        perror("write");
        close(fd);
        return -1;
    }

    close(fd);

    return 0;
}

// Function to set the GPIO pin to low
int set_gpio_low(int gpio) {
    int fd;
    char path[256];

    snprintf(path, sizeof(path), "%s/gpio%d/value", GPIO_SYSFS_PATH, gpio);

    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    if (write(fd, "0", 1) != 1) {
        perror("write");
        close(fd);
        return -1;
    }

    close(fd);

    return 0;
}

// Function to handle the SIGINT signal
void handle_sigint(int signo) {
    printf("Caught SIGINT, exiting now\n");
    exit(0);
}

int main(int argc, char **argv) {
    int red_light_fd, yellow_light_fd, green_light_fd;
    int red_light_state, yellow_light_state, green_light_state;

    // Set up the GPIO pins
    if (set_gpio_output(RED_LIGHT_GPIO) != 0) {
        fprintf(stderr, "Error setting RED_LIGHT_GPIO to output mode\n");
        return -1;
    }

    if (set_gpio_output(YELLOW_LIGHT_GPIO) != 0) {
        fprintf(stderr, "Error setting YELLOW_LIGHT_GPIO to output mode\n");
        return -1;
    }

    if (set_gpio_output(GREEN_LIGHT_GPIO) != 0) {
        fprintf(stderr, "Error setting GREEN_LIGHT_GPIO to output mode\n");
        return -1;
    }

    // Set up the signal handler
    if (signal(SIGINT, handle_sigint) == SIG_ERR) {
        perror("signal");
        return -1;
    }

    // Main loop
    while (1) {
        // Red light on
        red_light_state = 1;
        yellow_light_state = 0;
        green_light_state = 0;

        if (set_gpio_high(RED_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting RED_LIGHT_GPIO to high\n");
            return -1;
        }

        if (set_gpio_low(YELLOW_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting YELLOW_LIGHT_GPIO to low\n");
            return -1;
        }

        if (set_gpio_low(GREEN_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting GREEN_LIGHT_GPIO to low\n");
            return -1;
        }

        sleep(RED_LIGHT_DURATION);

        // Yellow light on
        red_light_state = 0;
        yellow_light_state = 1;
        green_light_state = 0;

        if (set_gpio_low(RED_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting RED_LIGHT_GPIO to low\n");
            return -1;
        }

        if (set_gpio_high(YELLOW_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting YELLOW_LIGHT_GPIO to high\n");
            return -1;
        }

        if (set_gpio_low(GREEN_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting GREEN_LIGHT_GPIO to low\n");
            return -1;
        }

        sleep(YELLOW_LIGHT_DURATION);

        // Green light on
        red_light_state = 0;
        yellow_light_state = 0;
        green_light_state = 1;

        if (set_gpio_low(RED_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting RED_LIGHT_GPIO to low\n");
            return -1;
        }

        if (set_gpio_low(YELLOW_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting YELLOW_LIGHT_GPIO to low\n");
            return -1;
        }

        if (set_gpio_high(GREEN_LIGHT_GPIO) != 0) {
            fprintf(stderr, "Error setting GREEN_LIGHT_GPIO to high\n");
            return -1;
        }

        sleep(GREEN_LIGHT_DURATION);
    }

    return 0;
}