//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

int num_asteroids;
int num_missiles;

struct asteroid {
    int x;
    int y;
    int velocity;
    int size;
};

struct missile {
    int x;
    int y;
    int velocity;
    int explosion_radius;
};

void* asteroid_thread(void* arg) {
    struct asteroid* asteroid = (struct asteroid*)arg;
    int i;

    for(i = 0; i < 100; i++) {
        asteroid->x += asteroid->velocity;
        asteroid->y += asteroid->velocity;

        printf("Asteroid at (%d, %d) with velocity %d\n", asteroid->x, asteroid->y, asteroid->velocity);
    }

    pthread_exit(NULL);
}

void* missile_thread(void* arg) {
    struct missile* missile = (struct missile*)arg;
    int i;

    for(i = 0; i < 100; i++) {
        missile->x += missile->velocity;
        missile->y += missile->velocity;

        printf("Missile at (%d, %d) with velocity %d\n", missile->x, missile->y, missile->velocity);
    }

    pthread_exit(NULL);
}

int main() {
    struct asteroid asteroids[NUM_THREADS];
    struct missile missiles[NUM_THREADS];

    srand(time(NULL));

    for(int i = 0; i < NUM_THREADS; i++) {
        asteroids[i].x = rand() % 100;
        asteroids[i].y = rand() % 100;
        asteroids[i].velocity = rand() % 10;
        asteroids[i].size = rand() % 10;

        missiles[i].x = rand() % 100;
        missiles[i].y = rand() % 100;
        missiles[i].velocity = rand() % 10;
        missiles[i].explosion_radius = rand() % 10;
    }

    pthread_t asteroids_threads[NUM_THREADS];
    pthread_t missiles_threads[NUM_THREADS];

    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&asteroids_threads[i], NULL, asteroid_thread, &(asteroids[i]));
        pthread_create(&missiles_threads[i], NULL, missile_thread, &(missiles[i]));
    }

    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(asteroids_threads[i], NULL);
        pthread_join(missiles_threads[i], NULL);
    }

    return 0;
}