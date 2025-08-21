//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <signal.h>
#include <string.h>

#define LED_FILE "/sys/class/leds/led0/brightness"

// Function to set the brightness of the LED
void setBrightness(int brightness) {
    int fd;
    char brightnessStr[10];
    snprintf(brightnessStr, sizeof(brightnessStr), "%d", brightness);

    fd = open(LED_FILE, O_WRONLY);
    if (fd == -1) {
        fprintf(stderr, "Error: Failed to open %s\n", LED_FILE);
        exit(1);
    }

    if (write(fd, brightnessStr, strlen(brightnessStr)) == -1) {
        fprintf(stderr, "Error: Failed to write to %s\n", LED_FILE);
        exit(1);
    }

    close(fd);
}

// Function to handle the SIGINT signal
void handle_sigint(int sig) {
    setBrightness(0);
    exit(0);
}

// Function to handle the SIGTERM signal
void handle_sigterm(int sig) {
    setBrightness(0);
    exit(0);
}

int main(int argc, char *argv[]) {
    // Register signal handlers
    signal(SIGINT, handle_sigint);
    signal(SIGTERM, handle_sigterm);

    // Set the initial brightness to 50%
    setBrightness(50);

    // Main loop
    while (1) {
        // Read the brightness value
        char *brightnessStr;
        int brightness;
        char *brightnessFile = "/sys/class/leds/led0/brightness";
        int fd = open(brightnessFile, O_RDONLY);
        if (fd == -1) {
            fprintf(stderr, "Error: Failed to open %s\n", brightnessFile);
            exit(1);
        }

        if (read(fd, &brightnessStr, sizeof(brightnessStr)) == -1) {
            fprintf(stderr, "Error: Failed to read from %s\n", brightnessFile);
            exit(1);
        }

        brightness = atoi(brightnessStr);

        // Set the new brightness
        if (brightness > 100) {
            brightness = 100;
        } else if (brightness < 0) {
            brightness = 0;
        }

        setBrightness(brightness);
    }

    return 0;
}