//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_LIGHTS 3

typedef struct {
    int id;
    int status; // 0: OFF, 1: ON
} Light;

Light lights[NUM_LIGHTS];
pthread_mutex_t light_mutex = PTHREAD_MUTEX_INITIALIZER;

void *control_light(void *arg) {
    int light_id = *((int *)arg);
    while (1) {
        char command[10];
        printf("Enter command for Light %d (ON/OFF/STATUS/EXIT): ", light_id + 1);
        scanf("%s", command);

        pthread_mutex_lock(&light_mutex);
        if (strcmp(command, "ON") == 0) {
            lights[light_id].status = 1;
            printf("Light %d turned ON\n", light_id + 1);
        } else if (strcmp(command, "OFF") == 0) {
            lights[light_id].status = 0;
            printf("Light %d turned OFF\n", light_id + 1);
        } else if (strcmp(command, "STATUS") == 0) {
            printf("Light %d is currently %s\n", light_id + 1, lights[light_id].status ? "ON" : "OFF");
        } else if (strcmp(command, "EXIT") == 0) {
            pthread_mutex_unlock(&light_mutex);
            break;
        } else {
            printf("Invalid command\n");
        }
        pthread_mutex_unlock(&light_mutex);
    }
    return NULL;
}

void *monitor_lights(void *arg) {
    while (1) {
        pthread_mutex_lock(&light_mutex);
        printf("\nCurrent Light Statuses:\n");
        for (int i = 0; i < NUM_LIGHTS; i++) {
            printf("Light %d: %s\n", i + 1, lights[i].status ? "ON" : "OFF");
        }
        pthread_mutex_unlock(&light_mutex);
        sleep(5); // Update every 5 seconds
    }
    return NULL;
}

int main() {
    pthread_t control_threads[NUM_LIGHTS];
    pthread_t monitor_thread;

    // Initialize lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].status = 0; // Initially OFF
    }

    // Create monitor thread
    if (pthread_create(&monitor_thread, NULL, monitor_lights, NULL) != 0) {
        perror("Failed to create monitor thread");
        return 1;
    }

    // Create control threads for each light
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (pthread_create(&control_threads[i], NULL, control_light, &lights[i].id) != 0) {
            perror("Failed to create control thread");
            return 1;
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(control_threads[i], NULL);
    }

    // Since the monitor runs indefinitely, we should cancel it.
    pthread_cancel(monitor_thread);
    pthread_join(monitor_thread, NULL);
    pthread_mutex_destroy(&light_mutex);

    printf("Smart Home Light Control System terminated.\n");
    return 0;
}