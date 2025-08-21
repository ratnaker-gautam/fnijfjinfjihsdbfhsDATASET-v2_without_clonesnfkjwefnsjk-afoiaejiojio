//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define NUM_LIGHTS 3

typedef struct {
    int id;
    bool is_on;
} Light;

typedef struct {
    int temperature;
    pthread_mutex_t lock;
} Thermostat;

typedef struct {
    bool is_armed;
} SecuritySystem;

Light lights[NUM_LIGHTS];
Thermostat thermostat;
SecuritySystem security;

pthread_mutex_t light_lock;
pthread_mutex_t security_lock;

void* control_lights(void* arg) {
    int id = *(int*)arg;
    while (true) {
        pthread_mutex_lock(&light_lock);
        lights[id].is_on = !lights[id].is_on;
        printf("Light %d is now %s\n", id + 1, lights[id].is_on ? "ON" : "OFF");
        pthread_mutex_unlock(&light_lock);
        sleep(2);
    }
    return NULL;
}

void* control_thermostat(void* arg) {
    while (true) {
        pthread_mutex_lock(&thermostat.lock);
        thermostat.temperature += (rand() % 3 - 1); // Random adjustment
        printf("Thermostat temperature is now %d°C\n", thermostat.temperature);
        pthread_mutex_unlock(&thermostat.lock);
        sleep(3);
    }
    return NULL;
}

void* control_security(void* arg) {
    while (true) {
        pthread_mutex_lock(&security_lock);
        security.is_armed = !security.is_armed;
        printf("Security system is now %s\n", security.is_armed ? "ARMED" : "DISARMED");
        pthread_mutex_unlock(&security_lock);
        sleep(5);
    }
    return NULL;
}

int main() {
    pthread_t light_threads[NUM_LIGHTS];
    pthread_t thermostat_thread;
    pthread_t security_thread;
    
    srand(time(NULL));
    
    // Initialize lights
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].is_on = false;
    }
    
    // Initialize thermostat
    thermostat.temperature = 22; // Default temperature
    pthread_mutex_init(&thermostat.lock, NULL);
    
    // Initialize security
    security.is_armed = false;
    pthread_mutex_init(&security_lock, NULL);
    
    // Initialize light lock
    pthread_mutex_init(&light_lock, NULL);

    // Create light threads
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (pthread_create(&light_threads[i], NULL, control_lights, &lights[i].id) != 0) {
            perror("Failed to create light thread");
            return 1;
        }
    }

    // Create thermostat thread
    if (pthread_create(&thermostat_thread, NULL, control_thermostat, NULL) != 0) {
        perror("Failed to create thermostat thread");
        return 1;
    }

    // Create security thread
    if (pthread_create(&security_thread, NULL, control_security, NULL) != 0) {
        perror("Failed to create security thread");
        return 1;
    }

    // Join threads (never actually reached in this simulation)
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(light_threads[i], NULL);
    }
    pthread_join(thermostat_thread, NULL);
    pthread_join(security_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&light_lock);
    pthread_mutex_destroy(&thermostat.lock);
    pthread_mutex_destroy(&security_lock);

    return 0;
}