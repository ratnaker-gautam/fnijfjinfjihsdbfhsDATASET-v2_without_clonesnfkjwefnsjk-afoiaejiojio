//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: Ken Thompson
// Smart Home Light Control
// by John Thompson

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// Define global variables
int light_state = 0;
int brightness = 0;

// Define signal handler for SIGUSR1
void handle_usr1(int signum) {
    light_state = 1;
    brightness = 100;
    printf("Light turned on\n");
}

// Define signal handler for SIGUSR2
void handle_usr2(int signum) {
    light_state = 0;
    brightness = 0;
    printf("Light turned off\n");
}

int main() {
    // Register signal handlers
    signal(SIGUSR1, handle_usr1);
    signal(SIGUSR2, handle_usr2);

    // Loop indefinitely
    while (1) {
        // If light is on, increase brightness
        if (light_state == 1) {
            brightness += 10;
            printf("Brightness increased to %d%%\n", brightness);
        }
        // If light is off, decrease brightness
        else if (light_state == 0) {
            brightness -= 10;
            printf("Brightness decreased to %d%%\n", brightness);
        }
        // If brightness is below 0, turn light off
        if (brightness < 0) {
            light_state = 0;
            brightness = 0;
            printf("Light turned off\n");
        }
        // If brightness is above 100, turn light on
        else if (brightness > 100) {
            light_state = 1;
            brightness = 100;
            printf("Light turned on\n");
        }
        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}