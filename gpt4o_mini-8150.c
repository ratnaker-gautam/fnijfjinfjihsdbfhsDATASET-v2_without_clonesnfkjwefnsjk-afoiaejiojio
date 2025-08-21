//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PARTICLES 10
#define WIDTH 100
#define HEIGHT 100
#define TIME_STEP 0.1
#define MAX_VELOCITY 5.0

typedef struct {
    float x, y; // Position
    float vx, vy; // Velocity
    int id;
} Particle;

Particle particles[NUM_PARTICLES];
pthread_mutex_t lock;

void initialize_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].id = i;
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % (int)(MAX_VELOCITY * 2 + 1)) - MAX_VELOCITY; // Random velocity
        particles[i].vy = (rand() % (int)(MAX_VELOCITY * 2 + 1)) - MAX_VELOCITY; // Random velocity
    }
}

void update_position(Particle *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Boundary collision detection
    if (p->x < 0 || p->x > WIDTH) {
        p->vx *= -1;
        p->x = fmax(0, fmin(p->x, WIDTH));
    }
    if (p->y < 0 || p->y > HEIGHT) {
        p->vy *= -1;
        p->y = fmax(0, fmin(p->y, HEIGHT));
    }
}

void *simulate_particle(void *arg) {
    Particle *p = (Particle *)arg;
    while (1) {
        pthread_mutex_lock(&lock);
        update_position(p);
        pthread_mutex_unlock(&lock);
        usleep(10000); // Sleep for 10 ms
    }
    return NULL;
}

void print_particles() {
    pthread_mutex_lock(&lock);
    printf("\nParticle positions:\n");
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%.2f, %.2f)\n", particles[i].id, particles[i].x, particles[i].y);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_PARTICLES];
    pthread_mutex_init(&lock, NULL);

    initialize_particles();

    // Create threads for particle simulation
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_create(&threads[i], NULL, simulate_particle, &particles[i]);
    }

    // Main loop to print particle positions and control simulation duration
    for (int step = 0; step < 100; step++) {
        sleep(1); // Update every second
        print_particles();
    }

    // Let's clean up threads (this won't happen in this simulation due to the infinite loop)
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    
    return 0;
}