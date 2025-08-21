//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: synchronous
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 0
#define LIGHT_OFF 1

// Light structure
typedef struct {
    int id;
    bool state;
    pthread_mutex_t lock;
} Light;

// Initialize light array
Light lights[MAX_LIGHTS] = {0};

// Function to toggle light state
void toggle_light(int light_id) {
    pthread_mutex_lock(&(lights[light_id].lock));
    lights[light_id].state = !lights[light_id].state;
    pthread_mutex_unlock(&(lights[light_id].lock));
}

// Function to handle button press event
void handle_button_press(int button_id) {
    int corresponding_light_id;

    // Assuming a one-to-one mapping between buttons and lights
    corresponding_light_id = button_id;

    // Toggle the corresponding light
    toggle_light(corresponding_light_id);

    printf("Button %d pressed. Light %d state is now %s\n", button_id, corresponding_light_id, lights[corresponding_light_id].state ? "ON" : "OFF");
}

// Main function
int main() {
    // Initialize all lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        pthread_mutex_init(&(lights[i].lock), NULL);
    }

    // Simulate button press events
    for (int i = 0; i < 5; i++) {
        handle_button_press(i);
        sleep(1); // Sleep for a second to simulate the delay between button presses
    }

    // Clean up
    for (int i = 0; i < MAX_LIGHTS; i++) {
        pthread_mutex_destroy(&(lights[i].lock));
    }

    return 0;
}