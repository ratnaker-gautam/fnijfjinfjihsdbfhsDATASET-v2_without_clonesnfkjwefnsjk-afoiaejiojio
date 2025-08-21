//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int state;
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;
pthread_mutex_t lock;

// Function to initialize a light
void init_light(char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, NAME_LENGTH);
        lights[light_count].state = LIGHT_OFF;
        light_count++;
    } else {
        printf("Reached maximum number of lights.\n");
    }
}

// Function to turn on a light
void turn_on_light(int index) {
    if (index >= 0 && index < light_count) {
        pthread_mutex_lock(&lock);
        lights[index].state = LIGHT_ON;
        pthread_mutex_unlock(&lock);
        printf("%s is turned ON.\n", lights[index].name);
    } else {
        printf("Invalid light index.\n");
    }
}

// Function to turn off a light
void turn_off_light(int index) {
    if (index >= 0 && index < light_count) {
        pthread_mutex_lock(&lock);
        lights[index].state = LIGHT_OFF;
        pthread_mutex_unlock(&lock);
        printf("%s is turned OFF.\n", lights[index].name);
    } else {
        printf("Invalid light index.\n");
    }
}

// Function to print the status of all lights
void print_light_status() {
    pthread_mutex_lock(&lock);
    printf("Light Status:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == LIGHT_ON ? "ON" : "OFF");
    }
    pthread_mutex_unlock(&lock);
}

// Function to parse commands
void *command_interface(void *arg) {
    char command[100];
    while (1) {
        printf("Enter command (on, off, status, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character
        char *token = strtok(command, " ");
        
        if (strcmp(token, "on") == 0) {
            token = strtok(NULL, " ");
            int index = atoi(token);
            turn_on_light(index);
        } else if (strcmp(token, "off") == 0) {
            token = strtok(NULL, " ");
            int index = atoi(token);
            turn_off_light(index);
        } else if (strcmp(token, "status") == 0) {
            print_light_status();
        } else if (strcmp(token, "exit") == 0) {
            printf("Exiting command interface.\n");
            break;
        } else {
            printf("Unknown command. Use: on <index>, off <index>, status, exit\n");
        }
    }
    return NULL;
}

// Main function
int main() {
    pthread_mutex_init(&lock, NULL);

    init_light("Living Room Light");
    init_light("Kitchen Light");
    init_light("Bedroom Light");
    init_light("Bathroom Light");
    
    pthread_t command_thread;
    pthread_create(&command_thread, NULL, command_interface, NULL);
    
    // Wait for command thread to finish
    pthread_join(command_thread, NULL);
    
    pthread_mutex_destroy(&lock);
    return 0;
}