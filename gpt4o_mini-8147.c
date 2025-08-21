//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_LIGHTS 10
#define COMMAND_STRING_LENGTH 100

// Structure to represent each light control
typedef struct {
    char name[20];
    int status; // 0=off, 1=on
    pthread_mutex_t lock;
} SmartLight;

// Global array of lights
SmartLight lights[MAX_LIGHTS];
int light_count = 0;

// Function to initialize lights
void init_lights() {
    for(int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].status = 0; // Light is initially off
        pthread_mutex_init(&lights[i].lock, NULL);
    }
    light_count = MAX_LIGHTS;
}

// Function to toggle light status
void toggle_light(int index) {
    pthread_mutex_lock(&lights[index].lock);
    lights[index].status = !lights[index].status;
    pthread_mutex_unlock(&lights[index].lock);
}

// Function to get the status of a light
void get_light_status(int index) {
    pthread_mutex_lock(&lights[index].lock);
    printf("%s is %s\n", lights[index].name, lights[index].status ? "ON" : "OFF");
    pthread_mutex_unlock(&lights[index].lock);
}

// Command processor
void *command_processor(void *arg) {
    char command[COMMAND_STRING_LENGTH];
    while(1) {
        printf("Enter command (e.g. 'toggle Light 1', 'status Light 2', 'exit'): ");
        fgets(command, COMMAND_STRING_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting command processor...\n");
            break;
        }
        
        char action[10], light_name[20];
        int light_num;
        if (sscanf(command, "%s Light %d", action, &light_num) == 2) {
            light_num--; // Convert to zero-based index
            if (light_num < light_count && light_num >= 0) {
                if (strcmp(action, "toggle") == 0) {
                    toggle_light(light_num);
                    printf("Toggled %s\n", lights[light_num].name);
                } else if (strcmp(action, "status") == 0) {
                    get_light_status(light_num);
                } else {
                    printf("Invalid command. Use 'toggle' or 'status'.\n");
                }
            } else {
                printf("Light number out of range. Please try again.\n");
            }
        } else {
            printf("Invalid command format. Please use 'toggle Light x' or 'status Light x'.\n");
        }
    }
    return NULL;
}

// Main function
int main() {
    pthread_t command_thread;

    init_lights();

    // Create a thread for command processing
    if (pthread_create(&command_thread, NULL, command_processor, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    // Wait for the command processor thread to finish
    pthread_join(command_thread, NULL);
    
    // Cleanup and exit
    for (int i = 0; i < light_count; i++) {
        pthread_mutex_destroy(&lights[i].lock);
    }
    
    return 0;
}