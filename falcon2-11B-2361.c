//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <time.h>

int main() {
    printf("Welcome to the Paranoid Traffic Light Controller!\n");

    // Initialize variables
    int green_time = 10;
    int yellow_time = 5;
    int red_time = 5;
    int current_light = 1;
    int next_light = 2;
    int cycle_time = 20;
    int cycles = 1;

    // Function to print current light status
    void print_light_status() {
        if (current_light == 1) {
            printf("Green\n");
        } else if (current_light == 2) {
            printf("Yellow\n");
        } else {
            printf("Red\n");
        }
    }

    // Function to change light status
    void change_light() {
        if (current_light == 1) {
            current_light = 2;
            next_light = 1;
        } else if (current_light == 2) {
            current_light = 1;
            next_light = 3;
        } else {
            current_light = 2;
            next_light = 1;
        }
    }

    // Main loop
    while (cycles < 1000) {
        // Print current light status
        print_light_status();

        // Wait for green time
        sleep(green_time);

        // Change light status
        change_light();

        // Wait for yellow time
        sleep(yellow_time);

        // Change light status
        change_light();

        // Wait for red time
        sleep(red_time);

        // Change light status
        change_light();

        // Increment cycle count
        cycles++;
    }

    // Print final light status
    print_light_status();

    return 0;
}