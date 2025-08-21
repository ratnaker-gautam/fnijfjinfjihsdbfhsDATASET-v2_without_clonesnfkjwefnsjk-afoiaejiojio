//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5

typedef struct {
    int position;
    int speed;
    char symbol;
} Car;

void initialize_cars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 3 + 1; // Speed between 1 and 3
        cars[i].symbol = 'A' + i; // Assign a unique character to each car
    }
}

void print_road(Car *cars) {
    char road[ROAD_LENGTH + 1] = { ' ' };

    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = cars[i].symbol;
        }
    }
  
    printf("Road: [%s]\n", road);
}

void update_cars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = ROAD_LENGTH; // Keep car on the road
        }
    }
}

void random_events(Car *cars) {
    int event = rand() % 10;
    if (event < 4) {
        printf("Oh no! A buffalo crossing the road!\n");
        for (int i = 0; i < NUM_CARS; i++) {
            if (cars[i].position > 0) {
                cars[i].position -= 1; // Cars must stop for a buffalo!
                printf("%c hits the brakes!\n", cars[i].symbol);
            }
        }
    }
}

int main() {
    Car cars[NUM_CARS];
    srand(time(NULL)); // Seed the random number generator

    initialize_cars(cars);
  
    printf("Welcome to the Traffic Flow Simulation!\n");
    printf("Watch out for the cars and the occasional buffalo!\n\n");

    for (int i = 0; i < 10; i++) {
        print_road(cars);
        printf("Time: %d seconds\n", i + 1);
        
        update_cars(cars);
        random_events(cars);
        
        sleep(1); // Wait for 1 second before the next update
        printf("\n");
    }

    printf("Simulation ended. All cars have reached their destination! (Or collided with the buffaloes.)\n");
    return 0;
}