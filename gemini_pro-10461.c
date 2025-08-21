//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time jumps
#define MAX_JUMPS 10

// Define the minimum and maximum time jump values
#define MIN_JUMP -1000
#define MAX_JUMP 1000

// Define the initial time
#define INITIAL_TIME 0

// Get a random number between two values
int get_random_number(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Simulate a time jump
void time_jump(int *time, int jump) {
    *time += jump;
}

// Print the current time
void print_time(int time) {
    printf("Current time: %d\n", time);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the time
    int time = INITIAL_TIME;

    // Print the initial time
    print_time(time);

    // Simulate the time jumps
    for (int i = 0; i < MAX_JUMPS; i++) {
        // Get a random time jump value
        int jump = get_random_number(MIN_JUMP, MAX_JUMP);

        // Simulate the time jump
        time_jump(&time, jump);

        // Print the current time
        print_time(time);
    }

    return 0;
}