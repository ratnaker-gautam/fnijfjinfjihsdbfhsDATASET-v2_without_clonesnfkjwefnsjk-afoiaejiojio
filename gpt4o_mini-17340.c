//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#define MAX_LIGHTS 10
#define BUFFER_SIZE 256

typedef struct {
    int id;
    char name[50];
    int isOn;
    pthread_mutex_t lock;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;
pthread_mutex_t commandLock;

void* controlLight(void* arg) {
    SmartLight* light = (SmartLight*)arg;

    while (1) {
        char command[BUFFER_SIZE];
        printf("Enter command for light %s (on/off/status/exit): ", light->name);
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        pthread_mutex_lock(&light->lock);
        if (strcmp(command, "on") == 0) {
            light->isOn = 1;
            printf("Light %s is turned ON\n", light->name);
        } else if (strcmp(command, "off") == 0) {
            light->isOn = 0;
            printf("Light %s is turned OFF\n", light->name);
        } else if (strcmp(command, "status") == 0) {
            printf("Light %s is currently %s\n", light->name, light->isOn ? "ON" : "OFF");
        } else if (strcmp(command, "exit") == 0) {
            pthread_mutex_unlock(&light->lock);
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
        pthread_mutex_unlock(&light->lock);
    }

    return NULL;
}

void signalHandler(int signum) {
    printf("Exiting program...\n");
    exit(signum);
}

int main() {
    signal(SIGINT, signalHandler);

    pthread_mutex_init(&commandLock, NULL);

    // Initialize lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].id = i + 1;
        lights[i].isOn = 0;
        pthread_mutex_init(&lights[i].lock, NULL);
    }

    lightCount = MAX_LIGHTS;

    for (int i = 0; i < lightCount; i++) {
        pthread_t thread;
        pthread_create(&thread, NULL, controlLight, (void*)&lights[i]);
        pthread_detach(thread);  // Detach thread to run independently
    }

    // Main loop to keep the program running
    while (1) {
        sleep(1);  // Allow other threads to run, adjust as necessary
    }

    // Cleanup
    for (int i = 0; i < lightCount; i++) {
        pthread_mutex_destroy(&lights[i].lock);
    }
    pthread_mutex_destroy(&commandLock);

    return 0;
}