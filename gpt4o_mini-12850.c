//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define NUM_PARTICLES 10
#define WIDTH 800
#define HEIGHT 600
#define TIME_STEP 0.05

typedef struct {
    float x, y;         // Position
    float vx, vy;       // Velocity
    int id;            // Particle ID
} Particle;

Particle particles[NUM_PARTICLES];
pthread_mutex_t lock;

void* updateParticle(void* arg) {
    Particle* p = (Particle*)arg;

    // Update the position of the particle
    while (1) {
        // Lock to safely update particle position
        pthread_mutex_lock(&lock);
        p->x += p->vx * TIME_STEP;
        p->y += p->vy * TIME_STEP;

        // Boundary collision detection
        if (p->x < 0 || p->x >= WIDTH) {
            p->vx *= -1; // Reverse velocity on collision with vertical walls
        }
        if (p->y < 0 || p->y >= HEIGHT) {
            p->vy *= -1; // Reverse velocity on collision with horizontal walls
        }
        pthread_mutex_unlock(&lock);

        usleep((int)(TIME_STEP * 1000000)); // Sleep for TIME_STEP microseconds
    }
    return NULL;
}

void initializeParticles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 200 - 100) / 100.0f; // Velocity between -1.0 and 1.0
        particles[i].vy = (rand() % 200 - 100) / 100.0f;
        particles[i].id = i;
    }
}

void printParticles() {
    pthread_mutex_lock(&lock);
    printf("\nParticle States:\n");
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Pos(%.2f, %.2f), Vel(%.2f, %.2f)\n", 
               particles[i].id, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_PARTICLES];
    pthread_mutex_init(&lock, NULL);
    
    initializeParticles();

    // Start threads for particle updates
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_create(&threads[i], NULL, updateParticle, (void*)&particles[i]);
    }

    // Main loop to print particle states asynchronously
    while (1) {
        printParticles();
        usleep(1000000); // Print every second
    }

    // Clean up
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&lock);
    return 0;
}