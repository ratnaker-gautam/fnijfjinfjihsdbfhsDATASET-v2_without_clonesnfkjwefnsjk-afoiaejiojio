//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <signal.h>

#define MAX_LIGHTS 10

typedef struct {
    int id;
    int is_on;
    int brightness;
} Light;

Light lights[MAX_LIGHTS];
pthread_mutex_t light_mutex;

void* control_light(void* arg) {
    int light_id = *((int*)arg);
    while (1) {
        pthread_mutex_lock(&light_mutex);
        if (lights[light_id].is_on) {
            printf("Light %d is ON with brightness %d%%.\n", lights[light_id].id, lights[light_id].brightness);
        } else {
            printf("Light %d is OFF.\n", lights[light_id].id);
        }
        pthread_mutex_unlock(&light_mutex);
        sleep(2);
    }
    return NULL;
}

void change_light_state(int id, int state, int brightness) {
    pthread_mutex_lock(&light_mutex);
    lights[id].is_on = state;
    lights[id].brightness = brightness;
    pthread_mutex_unlock(&light_mutex);
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nExiting Smart Home Light Control System.\n");
        exit(0);
    }
}

void show_light_status() {
    printf("\n=== Current Lights Status ===\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].is_on) {
            printf("Light %d: ON | Brightness: %d%%\n", lights[i].id, lights[i].brightness);
        } else {
            printf("Light %d: OFF\n", lights[i].id);
        }
    }
    printf("==============================\n");
}

int main() {
    signal(SIGINT, signal_handler);
    pthread_mutex_init(&light_mutex, NULL);
    
    // Initialize lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].is_on = 0;
        lights[i].brightness = 0;
    }

    pthread_t threads[MAX_LIGHTS];
    for (int i = 0; i < MAX_LIGHTS; i++) {
        int* light_id = malloc(sizeof(int));
        *light_id = i;
        pthread_create(&threads[i], NULL, control_light, light_id);
    }

    // Main user control loop
    char command[100];
    while (1) {
        printf("> Enter command (on/off/set/exit/status): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "status") == 0) {
            show_light_status();
        } else {
            int id, brightness;
            if (sscanf(command, "set %d %d", &id, &brightness) == 2) {
                if (id >= 0 && id < MAX_LIGHTS) {
                    change_light_state(id, 1, brightness);
                } else {
                    printf("Invalid light ID. Please enter a value between 0 and %d.\n", MAX_LIGHTS - 1);
                }
            } else if (sscanf(command, "on %d", &id) == 1) {
                if (id >= 0 && id < MAX_LIGHTS) {
                    change_light_state(id, 1, 100);
                } else {
                    printf("Invalid light ID. Please enter a value between 0 and %d.\n", MAX_LIGHTS - 1);
                }
            } else if (sscanf(command, "off %d", &id) == 1) {
                if (id >= 0 && id < MAX_LIGHTS) {
                    change_light_state(id, 0, 0);
                } else {
                    printf("Invalid light ID. Please enter a value between 0 and %d.\n", MAX_LIGHTS - 1);
                }
            } else {
                printf("Unknown command. Use 'on', 'off', 'set <ID> <brightness>', 'status' or 'exit'.\n");
            }
        }
    }

    // Cleanup
    for (int i = 0; i < MAX_LIGHTS; i++) {
        change_light_state(i, 0, 0);
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&light_mutex);
    printf("System shut down safely.\n");
    return 0;
}