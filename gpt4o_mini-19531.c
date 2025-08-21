//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define GRID_WIDTH 10
#define GRID_HEIGHT 10
#define NUM_CARS 5
#define SIMULATION_STEPS 20

typedef struct {
    int id;
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Car;

Car cars[NUM_CARS];
pthread_mutex_t grid_lock;

void *move_car(void *arg) {
    Car *car = (Car *)arg;
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        usleep(100000); // Sleep for 0.1 seconds

        pthread_mutex_lock(&grid_lock);
        switch (car->direction) {
            case 'N':
                if (car->y > 0) {
                    car->y--;
                }
                break;
            case 'S':
                if (car->y < GRID_HEIGHT - 1) {
                    car->y++;
                }
                break;
            case 'E':
                if (car->x < GRID_WIDTH - 1) {
                    car->x++;
                }
                break;
            case 'W':
                if (car->x > 0) {
                    car->x--;
                }
                break;
        }

        printf("Car %d moved to (%d, %d) facing %c\n", car->id, car->x, car->y, car->direction);
        pthread_mutex_unlock(&grid_lock);
    }
    return NULL;
}

void initialize_cars() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].x = rand() % GRID_WIDTH;
        cars[i].y = rand() % GRID_HEIGHT;
        switch (rand() % 4) {
            case 0: cars[i].direction = 'N'; break;
            case 1: cars[i].direction = 'E'; break;
            case 2: cars[i].direction = 'S'; break;
            case 3: cars[i].direction = 'W'; break;
        }
    }
}

int main() {
    pthread_t threads[NUM_CARS];
    pthread_mutex_init(&grid_lock, NULL);

    initialize_cars();

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&threads[i], NULL, move_car, (void *)&cars[i]);
    }

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&grid_lock);
    return 0;
}