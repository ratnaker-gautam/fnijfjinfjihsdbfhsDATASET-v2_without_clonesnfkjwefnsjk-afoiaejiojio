//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <time.h>

#define BUFSIZE 1024
#define INTERVAL 5
#define DAY_HOURS 24

typedef struct {
    char* name;
    int value;
} Device;

int main() {
    // Create devices
    Device devices[] = {
        {"Living Room Light", 0},
        {"Bedroom Light", 0},
        {"Kitchen Light", 0},
        {"AC", 0},
        {"Heater", 0},
        {"Fan", 0},
    };

    int num_devices = sizeof(devices) / sizeof(Device);

    printf("Smart Home Automation\n");
    printf("---------------------\n");

    for (int i = 0; i < num_devices; i++) {
        printf("Device: %s, Value: %d\n", devices[i].name, devices[i].value);
    }

    // Set up signal handlers
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    // Main loop
    while (1) {
        for (int i = 0; i < num_devices; i++) {
            // Check if device is turned on
            if (devices[i].value) {
                // Turn off device
                devices[i].value = 0;
                printf("Turning off device: %s\n", devices[i].name);
            } else {
                // Turn on device
                devices[i].value = 1;
                printf("Turning on device: %s\n", devices[i].name);
            }
        }

        // Sleep for INTERVAL seconds
        sleep(INTERVAL);
    }

    return 0;
}