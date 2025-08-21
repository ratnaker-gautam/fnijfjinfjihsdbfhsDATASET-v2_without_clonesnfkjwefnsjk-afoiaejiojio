//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_ROUTES 5

typedef struct {
    int id;
    char route[50];
    int distance; // in kilometers
} Car;

Car cars[MAX_CARS];
pthread_mutex_t car_mutex[MAX_CARS];
int car_count = 0;

void *navigate(void *arg) {
    Car *car = (Car *)arg;

    // Simulating navigation by sleeping for given distance
    int travel_time = car->distance; // Assume 1 km takes 1 second
    printf("Car %d starting navigation on route: %s (Distance: %d km)\n", 
           car->id, car->route, car->distance);
    sleep(travel_time);
    printf("Car %d has reached the destination on route: %s\n", car->id, car->route);
    
    return NULL;
}

void add_car(const char *route, int distance) {
    pthread_mutex_lock(&car_mutex[car_count]);

    if (car_count >= MAX_CARS) {
        printf("Maximum number of cars reached!\n");
    } else {
        Car *new_car = &cars[car_count];
        new_car->id = car_count + 1; // Cars are indexed from 1
        strncpy(new_car->route, route, sizeof(new_car->route));
        new_car->distance = distance;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, navigate, new_car);
        pthread_detach(thread_id); // Allow thread to run independently

        car_count++;
    }
    
    pthread_mutex_unlock(&car_mutex[car_count - 1]);
}

int main() {
    // Initialize mutexes for each car
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_mutex_init(&car_mutex[i], NULL);
    }

    // Simulating adding cars with routes
    add_car("Route 66", 5);
    sleep(1);
    add_car("I-80", 3);
    sleep(1);
    add_car("Pacific Coast Highway", 7);
    sleep(1);
    add_car("US Route 1", 10);
    sleep(1);
    add_car("Glacier National Park", 4);
    
    // Wait for user input to exit
    printf("Press Enter to exit the simulation...\n");
    getchar();

    // Cleanup
    for (int i = 0; i < MAX_CARS; i++) {
        pthread_mutex_destroy(&car_mutex[i]);
    }

    return 0;
}