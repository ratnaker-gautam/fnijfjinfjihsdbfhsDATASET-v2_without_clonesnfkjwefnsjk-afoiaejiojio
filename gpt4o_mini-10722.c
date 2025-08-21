//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define MAX_USERS 5
#define MAX_COLOR_LENGTH 30

typedef struct {
    int id;
    int state; // 0 - OFF, 1 - ON
    char color[MAX_COLOR_LENGTH];
    int brightness; // 0 to 100
    pthread_mutex_t lock;
} SmartLight;

SmartLight lights[MAX_LIGHTS];

void* user_control(void* arg) {
    int user_id = *((int*)arg);
    free(arg);
    
    char command[100];
    int light_id;

    while (1) {
        printf("User %d, enter command (format: <light_id> <command>): ", user_id);
        fgets(command, sizeof(command), stdin);
        
        sscanf(command, "%d %s", &light_id, command);
        
        if (light_id < 0 || light_id >= MAX_LIGHTS) {
            printf("Invalid light id. Choose from 0 to %d.\n", MAX_LIGHTS - 1);
            continue;
        }

        pthread_mutex_lock(&lights[light_id].lock);
        
        if (strcmp(command, "ON") == 0) {
            lights[light_id].state = 1;
            printf("User %d switched Light %d ON.\n", user_id, light_id);
        } else if (strcmp(command, "OFF") == 0) {
            lights[light_id].state = 0;
            printf("User %d switched Light %d OFF.\n", user_id, light_id);
        } else if (strcmp(command, "COLOR") == 0) {
            char color[MAX_COLOR_LENGTH];
            sscanf(command + strlen(command), "%s", color);
            strcpy(lights[light_id].color, color);
            printf("User %d changed Light %d color to %s.\n", user_id, light_id, color);
        } else if (strcmp(command, "BRIGHTNESS") == 0) {
            int brightness;
            sscanf(command + strlen(command), "%d", &brightness);
            if (brightness < 0 || brightness > 100) {
                printf("Brightness must be between 0 and 100.\n");
            } else {
                lights[light_id].brightness = brightness;
                printf("User %d set Light %d brightness to %d.\n", user_id, light_id, brightness);
            }
        } else {
            printf("Unknown command.\n");
        }
        
        pthread_mutex_unlock(&lights[light_id].lock);
    }
    
    return NULL;
}

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].state = 0; // Initially OFF
        strcpy(lights[i].color, "White");
        lights[i].brightness = 100; // Default brightness
        pthread_mutex_init(&lights[i].lock, NULL);
    }
}

int main() {
    pthread_t users[MAX_USERS];
    initialize_lights();

    for (int i = 0; i < MAX_USERS; i++) {
        int* user_id = malloc(sizeof(int));
        *user_id = i;
        pthread_create(&users[i], NULL, user_control, user_id);
    }

    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(users[i], NULL);
    }
    
    for (int i = 0; i < MAX_LIGHTS; i++) {
        pthread_mutex_destroy(&lights[i].lock);
    }

    return 0;
}