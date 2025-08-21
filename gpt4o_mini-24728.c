//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

#define MAX_CARS 10
#define GRID_SIZE 5

typedef struct {
    int id;
    int x;
    int y;
    bool active;
} Car;

Car cars[MAX_CARS];
pthread_mutex_t mutex;

void *drive(void *param) {
    Car *car = (Car *)param;
    
    while (car->active) {
        pthread_mutex_lock(&mutex);
        
        // Simple logic to move the car around a grid
        int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right
        switch (direction) {
            case 0: // Move up
                if (car->x > 0) car->x--;
                break;
            case 1: // Move down
                if (car->x < GRID_SIZE - 1) car->x++;
                break;
            case 2: // Move left
                if (car->y > 0) car->y--;
                break;
            case 3: // Move right
                if (car->y < GRID_SIZE - 1) car->y++;
                break;
        }

        printf("Car %d moved to (%d, %d)\n", car->id, car->x, car->y);
        
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    
    return NULL;
}

void initialize_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
        cars[i].active = true;
    }
}

void cleanup_cars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].active = false;
    }
    printf("Cleaning up cars...\n");
}

int main() {
    srand(time(0));
    
    pthread_t threads[MAX_CARS];
    pthread_mutex_init(&mutex, NULL);
    
    initialize_cars();
    
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_create(&threads[i], NULL, drive, &cars[i]);
    }
    
    sleep(10); // Let the cars drive for a while
    cleanup_cars();
    
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    pthread_mutex_destroy(&mutex);
    
    printf("Traffic simulation ended. All cars have stopped.\n");
    return 0;
}