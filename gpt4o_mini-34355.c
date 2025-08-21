//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_LIGHTS 3
#define NUM_AC_UNITS 2
#define NUM_DOORS 1

typedef enum { OFF, ON } State;

typedef struct {
    int id;
    State state;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} SmartLight;

typedef struct {
    int id;
    State state;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} SmartAC;

typedef struct {
    int id;
    State state;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} SmartDoor;

SmartLight lights[NUM_LIGHTS];
SmartAC ac_units[NUM_AC_UNITS];
SmartDoor doors[NUM_DOORS];

void* control_lights(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_mutex_lock(&lights[id].lock);
        if (lights[id].state == OFF) {
            printf("Turning ON Light %d\n", id);
            lights[id].state = ON;
            pthread_cond_broadcast(&lights[id].cond);
        } else {
            printf("Turning OFF Light %d\n", id);
            lights[id].state = OFF;
        }
        pthread_mutex_unlock(&lights[id].lock);
        sleep(2);  // Simulate time delay
    }
    return NULL;
}

void* control_ac(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_mutex_lock(&ac_units[id].lock);
        if (ac_units[id].state == OFF) {
            printf("Turning ON AC Unit %d\n", id);
            ac_units[id].state = ON;
            pthread_cond_broadcast(&ac_units[id].cond);
        } else {
            printf("Turning OFF AC Unit %d\n", id);
            ac_units[id].state = OFF;
        }
        pthread_mutex_unlock(&ac_units[id].lock);
        sleep(3);  // Simulate time delay
    }
    return NULL;
}

void* control_doors(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_mutex_lock(&doors[id].lock);
        if (doors[id].state == OFF) {
            printf("Unlocking Door %d\n", id);
            doors[id].state = ON;
            pthread_cond_broadcast(&doors[id].cond);
        } else {
            printf("Locking Door %d\n", id);
            doors[id].state = OFF;
        }
        pthread_mutex_unlock(&doors[id].lock);
        sleep(4);  // Simulate time delay
    }
    return NULL;
}

int main() {
    pthread_t light_threads[NUM_LIGHTS];
    pthread_t ac_threads[NUM_AC_UNITS];
    pthread_t door_threads[NUM_DOORS];
    int light_ids[NUM_LIGHTS];
    int ac_ids[NUM_AC_UNITS];
    int door_ids[NUM_DOORS];

    // Initialize lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].state = OFF;
        pthread_mutex_init(&lights[i].lock, NULL);
        pthread_cond_init(&lights[i].cond, NULL);
        light_ids[i] = i;
        pthread_create(&light_threads[i], NULL, control_lights, &light_ids[i]);
    }

    // Initialize AC units
    for (int i = 0; i < NUM_AC_UNITS; i++) {
        ac_units[i].id = i;
        ac_units[i].state = OFF;
        pthread_mutex_init(&ac_units[i].lock, NULL);
        pthread_cond_init(&ac_units[i].cond, NULL);
        ac_ids[i] = i;
        pthread_create(&ac_threads[i], NULL, control_ac, &ac_ids[i]);
    }

    // Initialize doors
    for (int i = 0; i < NUM_DOORS; i++) {
        doors[i].id = i;
        doors[i].state = OFF;
        pthread_mutex_init(&doors[i].lock, NULL);
        pthread_cond_init(&doors[i].cond, NULL);
        door_ids[i] = i;
        pthread_create(&door_threads[i], NULL, control_doors, &door_ids[i]);
    }

    // Join threads (not reachable in this simulation, but good practice)
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(light_threads[i], NULL);
    }
    for (int i = 0; i < NUM_AC_UNITS; i++) {
        pthread_join(ac_threads[i], NULL);
    }
    for (int i = 0; i < NUM_DOORS; i++) {
        pthread_join(door_threads[i], NULL);
    }

    // Cleanup mutexes and condition variables (never reached)
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_mutex_destroy(&lights[i].lock);
        pthread_cond_destroy(&lights[i].cond);
    }
    for (int i = 0; i < NUM_AC_UNITS; i++) {
        pthread_mutex_destroy(&ac_units[i].lock);
        pthread_cond_destroy(&ac_units[i].cond);
    }
    for (int i = 0; i < NUM_DOORS; i++) {
        pthread_mutex_destroy(&doors[i].lock);
        pthread_cond_destroy(&doors[i].cond);
    }

    return 0;
}