//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_LIGHTS 5

typedef enum {
    OFF,
    ON,
    DIM
} LightState;

typedef struct {
    int id;
    LightState state;
    int brightness; // 0 for OFF, 100 for fully ON
    pthread_mutex_t lock;
} SmartLight;

SmartLight lights[NUM_LIGHTS];

void* control_light(void* arg) {
    SmartLight* light = (SmartLight*)arg;
    while (1) {
        pthread_mutex_lock(&light->lock);
        if (light->state == ON) {
            printf("Light %d is ON with brightness %d%%\n", light->id, light->brightness);
        } else if (light->state == DIM) {
            printf("Light %d is DIM at %d%% brightness\n", light->id, light->brightness);
        } else {
            printf("Light %d is OFF\n", light->id);
        }
        pthread_mutex_unlock(&light->lock);
        sleep(2);
    }
    return NULL;
}

void initialize_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].state = OFF;
        lights[i].brightness = 0;
        pthread_mutex_init(&lights[i].lock, NULL);
        pthread_t thread;
        pthread_create(&thread, NULL, control_light, (void*)&lights[i]);
        pthread_detach(thread);
    }
}

void set_light_state(int id, LightState state, int brightness) {
    if (id < 0 || id >= NUM_LIGHTS) {
        printf("Invalid light ID: %d\n", id);
        return;
    }
    pthread_mutex_lock(&lights[id].lock);
    lights[id].state = state;
    if (state == ON || state == DIM) {
        lights[id].brightness = brightness > 100 ? 100 : (brightness < 0 ? 0 : brightness);
    }
    pthread_mutex_unlock(&lights[id].lock);
}

void display_menu() {
    printf("\nSmart Home Light Control\n");
    printf("1. Turn ON Light\n");
    printf("2. Turn OFF Light\n");
    printf("3. Dim Light\n");
    printf("4. Exit\n");
}

int main() {
    initialize_lights();

    int choice, light_id, brightness;
    while (1) {
        display_menu();
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter light ID (0-%d): ", NUM_LIGHTS - 1);
                scanf("%d", &light_id);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                set_light_state(light_id, ON, brightness);
                break;
            case 2:
                printf("Enter light ID (0-%d): ", NUM_LIGHTS - 1);
                scanf("%d", &light_id);
                set_light_state(light_id, OFF, 0);
                break;
            case 3:
                printf("Enter light ID (0-%d): ", NUM_LIGHTS - 1);
                scanf("%d", &light_id);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                set_light_state(light_id, DIM, brightness);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}