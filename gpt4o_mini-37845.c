//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

volatile bool running = true;

void handle_signal(int signal) {
    running = false;
}

void display_light(const char* color) {
    printf("\nCurrent Light: %s\n", color);
    fflush(stdout);
}

void delay(int seconds) {
    sleep(seconds);
}

void traffic_light_controller() {
    const char* colors[] = {"RED", "GREEN", "YELLOW"};
    int durations[] = {5, 5, 2}; // RED for 5 sec, GREEN for 5 sec, YELLOW for 2 sec
    int state = 0;

    while (running) {
        // Display the current light
        display_light(colors[state]);
        
        // Delay for the specified duration
        delay(durations[state]);
        
        // Move to the next state in a circular manner
        state = (state + 1) % 3;
    }
    printf("\nTraffic light controller stopping...\n");
}

int main() {
    // Set up signal handling
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    printf("Starting Traffic Light Controller...\n");
    
    traffic_light_controller();

    return 0;
}