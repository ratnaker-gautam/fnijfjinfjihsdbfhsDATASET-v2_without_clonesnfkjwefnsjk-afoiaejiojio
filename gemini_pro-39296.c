//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Device states
typedef enum {
    OFF,
    ON
} device_state_t;

// Probabilities for device state transitions
static const float p_on_off = 0.1;
static const float p_off_on = 0.2;

// Get a random device state
device_state_t get_random_state()
{
    float random_num = (float)rand() / RAND_MAX;

    if (random_num < p_on_off) {
        return OFF;
    } else {
        return ON;
    }
}

// Update the device state based on the probabilities
void update_state(device_state_t *state)
{
    float random_num = (float)rand() / RAND_MAX;

    if (*state == ON) {
        if (random_num < p_on_off) {
            *state = OFF;
        }
    } else {
        if (random_num < p_off_on) {
            *state = ON;
        }
    }
}

// Print the device state
void print_state(device_state_t state)
{
    if (state == ON) {
        printf("Device is ON\n");
    } else {
        printf("Device is OFF\n");
    }
}

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the device state
    device_state_t state = get_random_state();

    // Simulate the device state transitions
    for (int i = 0; i < 100; i++) {
        update_state(&state);
        print_state(state);
        usleep(100000);
    }

    return 0;
}