//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 5
#define TIME_STEP 1.0 
#define GRAVITY_CONST 0.1 

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
} Planet;

Planet planets[NUM_PLANETS];
pthread_mutex_t mutex;

void* update_planet(void* arg) {
    int index = *(int*)arg;
    free(arg); // Free the allocated memory for the thread index

    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Calculate gravitational force with other planets
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (j != index) {
                double dx = planets[j].x - planets[index].x;
                double dy = planets[j].y - planets[index].y;
                double dist_sq = dx * dx + dy * dy;
                double dist = sqrt(dist_sq);
                double force = (GRAVITY_CONST * planets[index].mass * planets[j].mass) / dist_sq;

                // Update velocities based on force
                planets[index].vx += (force / planets[index].mass) * (dx / dist) * TIME_STEP;
                planets[index].vy += (force / planets[index].mass) * (dy / dist) * TIME_STEP;
            }
        }
        
        // Update position based on velocity
        planets[index].x += planets[index].vx * TIME_STEP;
        planets[index].y += planets[index].vy * TIME_STEP;

        pthread_mutex_unlock(&mutex);
        
        // Sleep for a while to simulate time passing
        usleep(50000); // Sleep for 0.05 seconds
    }
    return NULL;
}

void initialize_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = rand() % 100;
        planets[i].y = rand() % 100;
        planets[i].vx = (rand() % 200 - 100) / 100.0; // Random velocity between -1 and 1
        planets[i].vy = (rand() % 200 - 100) / 100.0; // Random velocity between -1 and 1
        planets[i].mass = (rand() % 10 + 1); // Random mass between 1 and 10
    }
}

void print_planets() {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f) Mass(%.2f)\n", 
               i, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy, planets[i].mass);
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_PLANETS];
    pthread_mutex_init(&mutex, NULL);

    initialize_planets();

    for (int i = 0; i < NUM_PLANETS; i++) {
        int* index = malloc(sizeof(int));
        *index = i;
        pthread_create(&threads[i], NULL, update_planet, index);
    }

    while (1) {
        print_planets();
        usleep(200000); // Print every 0.2 seconds
    }
    
    // Cleanup threads (not reachable but good to note)
    for (int i = 0; i < NUM_PLANETS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}