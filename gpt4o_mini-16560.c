//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_LIGHTS 5
#define MAX_NAME_LENGTH 20

// Light state enumeration
typedef enum {
    OFF,
    ON
} LightState;

// Light structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    LightState state;
    pthread_mutex_t lock;
} SmartLight;

// Function to initialize a smart light
void init_light(SmartLight *light, const char *name) {
    strncpy(light->name, name, MAX_NAME_LENGTH);
    light->state = OFF;
    pthread_mutex_init(&(light->lock), NULL);
}

// Function to change light state
void toggle_light(SmartLight *light) {
    pthread_mutex_lock(&(light->lock));
    if (light->state == OFF) {
        light->state = ON;
        printf("%s is now ON\n", light->name);
    } else {
        light->state = OFF;
        printf("%s is now OFF\n", light->name);
    }
    pthread_mutex_unlock(&(light->lock));
}

// Function to display the current state of the lights
void display_lights(SmartLight *lights, int count) {
    printf("Current states of the lights:\n");
    for (int i = 0; i < count; i++) {
        pthread_mutex_lock(&(lights[i].lock));
        printf("%s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
        pthread_mutex_unlock(&(lights[i].lock));
    }
}

// Function to control a light by name
void control_light(SmartLight *lights, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            toggle_light(&(lights[i]));
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

// Function to simulate user input for controlling the lights
void *user_input(void *arg) {
    SmartLight *lights = (SmartLight *)arg;
    char command[50];
    
    while (1) {
        printf("Enter a command (toggle [light_name] or display to see all lights): ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = '\0';

        if (strncmp(command, "toggle ", 7) == 0) {
            control_light(lights, NUM_LIGHTS, command + 7);
        } else if (strcmp(command, "display") == 0) {
            display_lights(lights, NUM_LIGHTS);
        } else {
            printf("Unknown command.\n");
        }
    }
    return NULL;
}

int main() {
    SmartLight lights[NUM_LIGHTS];
    
    // Initialize lights
    init_light(&lights[0], "Living Room");
    init_light(&lights[1], "Bedroom");
    init_light(&lights[2], "Kitchen");
    init_light(&lights[3], "Bathroom");
    init_light(&lights[4], "Dining Room");

    // Create a thread for user input
    pthread_t input_thread;
    pthread_create(&input_thread, NULL, user_input, (void *)lights);

    // Main thread continues with other operations, if needed
    while (1) {
        sleep(1); // Main thread sleeps to allow input thread to take control
    }

    // Clean up (not reachable in this simple program)
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_mutex_destroy(&(lights[i].lock));
    }

    return 0;
}