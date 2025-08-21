//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define ROAD_LENGTH 50
#define CAR_COUNT 10
#define MAX_SPEED 3
#define MIN_SPEED 1

typedef struct {
    int id;
    int position;
    int speed;
    int isMoving;
} Car;

Car cars[CAR_COUNT];
pthread_mutex_t lock;

void* move_car(void* arg) {
    Car* car = (Car*)arg;
    
    while (1) {
        pthread_mutex_lock(&lock);
        
        if (car->isMoving) {
            car->position += car->speed;
            if (car->position >= ROAD_LENGTH) {
                car->position = 0; // Wrap around the road
            }
        }
        
        pthread_mutex_unlock(&lock);
        
        // Print the current state of the road
        system("clear");
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (i == car->position) {
                printf("C");
            } else {
                printf("-");
            }
        }
        printf("\n");
        
        usleep(500000); // Sleep for 0.5 seconds
    }
    return NULL;
}

void initialize_car(Car* car, int id) {
    car->id = id;
    car->position = rand() % ROAD_LENGTH;
    car->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    car->isMoving = 1; // Start moving by default
}

void display_cars() {
    printf("Current cars on the road:\n");
    for (int i = 0; i < CAR_COUNT; i++) {
        printf("Car ID: %d, Position: %d, Speed: %d, %s\n", 
               cars[i].id, cars[i].position, cars[i].speed, 
               cars[i].isMoving ? "Moving" : "Stopped");
    }
}

int main() {
    pthread_t threads[CAR_COUNT];
    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);
    
    // Initialize cars
    for (int i = 0; i < CAR_COUNT; i++) {
        initialize_car(&cars[i], i);
        pthread_create(&threads[i], NULL, move_car, (void*)&cars[i]);
    }

    char command;
    while (1) {
        display_cars();
        printf("Press 's' to stop a moving car, 'r' to resume, or 'q' to quit:\n");
        command = getchar();
        getchar(); // To consume the newline character
        
        if (command == 'q') {
            break; // Exit simulation
        } else if (command == 's') {
            printf("Enter car ID to stop (0-%d): ", CAR_COUNT - 1);
            int car_id;
            scanf("%d", &car_id);
            getchar(); // To consume the newline character
            if (car_id >= 0 && car_id < CAR_COUNT) {
                pthread_mutex_lock(&lock);
                cars[car_id].isMoving = 0; // Stop the car
                pthread_mutex_unlock(&lock);
            } else {
                printf("Invalid Car ID!\n");
            }
        } else if (command == 'r') {
            printf("Enter car ID to resume (0-%d): ", CAR_COUNT - 1);
            int car_id;
            scanf("%d", &car_id);
            getchar(); // To consume the newline character
            if (car_id >= 0 && car_id < CAR_COUNT) {
                pthread_mutex_lock(&lock);
                cars[car_id].isMoving = 1; // Resume the car
                pthread_mutex_unlock(&lock);
            } else {
                printf("Invalid Car ID!\n");
            }
        }
        usleep(500000); // Sleep for 0.5 seconds to prevent too rapid loops
    }

    // Clean up
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].isMoving = 0; // Stop all cars before exiting
        pthread_cancel(threads[i]); // Cancel the threads
    }
    
    pthread_mutex_destroy(&lock);
    printf("Traffic simulation ended.\n");
    return 0;
}