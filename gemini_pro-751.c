//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100
#define MIN_SPEED 10
#define PROB_ACCELERATE 0.5
#define PROB_DECELERATE 0.5
#define PROB_CHANGE_LANE 0.1

typedef struct
{
    int x;
    int y;
    int speed;
    int lane;
} car;

void initialize_cars(car *cars)
{
    for (int i = 0; i < NUM_CARS; i++)
    {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % 3;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        cars[i].lane = rand() % 3;
    }
}

void update_cars(car *cars)
{
    for (int i = 0; i < NUM_CARS; i++)
    {
        // Update the car's position
        cars[i].x += cars[i].speed;

        // Check if the car has reached the end of the road
        if (cars[i].x >= ROAD_LENGTH)
        {
            cars[i].x = 0;
        }

        // Check if the car is too close to the car in front of it
        int car_ahead = i - 1;
        if (car_ahead < 0)
        {
            car_ahead = NUM_CARS - 1;
        }
        if (cars[i].x - cars[car_ahead].x < 10)
        {
            // Decelerate the car
            cars[i].speed -= 1;
        }

        // Check if the car is in the same lane as the car next to it
        int car_next = i + 1;
        if (car_next >= NUM_CARS)
        {
            car_next = 0;
        }
        if (cars[i].y == cars[car_next].y)
        {
            // Change lanes if possible
            if (rand() % 100 < PROB_CHANGE_LANE * 100)
            {
                if (cars[i].y < 2)
                {
                    cars[i].y += 1;
                }
                else if (cars[i].y > 0)
                {
                    cars[i].y -= 1;
                }
            }
        }

        // Accelerate or decelerate the car
        if (rand() % 100 < PROB_ACCELERATE * 100)
        {
            cars[i].speed += 1;
        }
        if (rand() % 100 < PROB_DECELERATE * 100)
        {
            cars[i].speed -= 1;
        }

        // Make sure the car's speed is within the legal limits
        if (cars[i].speed < MIN_SPEED)
        {
            cars[i].speed = MIN_SPEED;
        }
        if (cars[i].speed > MAX_SPEED)
        {
            cars[i].speed = MAX_SPEED;
        }
    }
}

void draw_cars(car *cars)
{
    for (int i = 0; i < NUM_CARS; i++)
    {
        printf("%d %d %d %d\n", cars[i].x, cars[i].y, cars[i].speed, cars[i].lane);
    }
}

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of cars
    car cars[NUM_CARS];

    // Initialize the cars
    initialize_cars(cars);

    // Update the cars
    for (int i = 0; i < 1000; i++)
    {
        update_cars(cars);
    }

    // Draw the cars
    draw_cars(cars);

    return 0;
}