//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Road parameters
#define ROAD_LENGTH 100
#define NUM_LANES 3
#define SPEED_LIMIT 100

// Car parameters
#define CAR_LENGTH 5
#define CAR_MIN_SPEED 20
#define CAR_MAX_SPEED 80

// Simulation parameters
#define NUM_CARS 100
#define SIMULATION_TIME 100

// Car struct
typedef struct car {
    int id;
    int lane;
    double position;
    double speed;
} car_t;

// Road struct
typedef struct road {
    car_t cars[NUM_CARS];
    int num_cars;
} road_t;

// Mutex for accessing the road
pthread_mutex_t road_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to initialize the road
void init_road(road_t *road) {
    road->num_cars = 0;
    for (int i = 0; i < NUM_CARS; i++) {
        road->cars[i].id = i;
        road->cars[i].lane = rand() % NUM_LANES;
        road->cars[i].position = rand() % ROAD_LENGTH;
        road->cars[i].speed = CAR_MIN_SPEED + (rand() % (CAR_MAX_SPEED - CAR_MIN_SPEED));
    }
}

// Function to update the car's position
void update_car(car_t *car, double delta_t) {
    car->position += car->speed * delta_t;
    if (car->position > ROAD_LENGTH) {
        car->position -= ROAD_LENGTH;
    }
}

// Function to check for collisions
int check_collisions(road_t *road) {
    for (int i = 0; i < road->num_cars; i++) {
        car_t *car1 = &road->cars[i];
        for (int j = i + 1; j < road->num_cars; j++) {
            car_t *car2 = &road->cars[j];
            if (car1->lane == car2->lane && fabs(car1->position - car2->position) < CAR_LENGTH) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to simulate the traffic flow
void *simulate_traffic(void *arg) {
    road_t *road = (road_t *)arg;
    double delta_t = 0.1; // Time step

    while (!check_collisions(road)) {
        pthread_mutex_lock(&road_mutex);
        for (int i = 0; i < road->num_cars; i++) {
            update_car(&road->cars[i], delta_t);
        }
        pthread_mutex_unlock(&road_mutex);
        usleep(10000); // Sleep for 10ms
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    road_t road;
    init_road(&road);

    pthread_t thread;
    pthread_create(&thread, NULL, simulate_traffic, &road);

    while (!check_collisions(&road)) {
        // Do something else...
    }

    pthread_join(thread, NULL);

    printf("A collision occurred!\n");

    return 0;
}