//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to represent a car
typedef struct {
    int id;
    double speed;
    int lane;
} Car;

// Define a structure to represent a traffic light
typedef struct {
    int phase;
} TrafficLight;

// Define a structure to represent a road segment
typedef struct {
    int length;
    int numLanes;
    int numTrafficLights;
} RoadSegment;

int main() {
    // Create an array of 10 Car objects
    Car cars[10];

    // Create an array of 5 TrafficLight objects
    TrafficLight trafficLights[5];

    // Create an array of 4 RoadSegment objects
    RoadSegment roadSegments[4];

    // Initialize the variables
    int numCars = 0;
    int numTrafficLights = 0;
    int numRoadSegments = 0;
    int i, j;

    // Initialize the traffic lights
    for (i = 0; i < 5; i++) {
        trafficLights[i].phase = 0;
    }

    // Initialize the road segments
    for (i = 0; i < 4; i++) {
        roadSegments[i].length = 100;
        roadSegments[i].numLanes = 2;
        roadSegments[i].numTrafficLights = 0;
    }

    // Initialize the cars
    for (i = 0; i < 10; i++) {
        cars[i].id = i;
        cars[i].speed = 60;
        cars[i].lane = 0;
    }

    // Generate a random number to determine the initial phase of the traffic lights
    srand(time(NULL));
    int randomPhase = rand() % 4;
    trafficLights[0].phase = randomPhase;

    // Initialize the road segment length and traffic light count
    for (i = 0; i < 4; i++) {
        roadSegments[i].length = 100;
        roadSegments[i].numTrafficLights = 0;
    }

    // Loop until all cars have passed through all road segments
    while (numCars < 10) {
        // Update the traffic light phase
        trafficLights[0].phase = (trafficLights[0].phase + 1) % 4;

        // Check if the current car has reached the end of the road segment
        if (cars[numCars].lane == roadSegments[0].numLanes - 1) {
            // Calculate the time it takes for the car to pass the road segment
            double time = (roadSegments[0].length / cars[numCars].speed);

            // Wait for the car to pass the road segment
            sleep(time);

            // Update the car's position
            cars[numCars].lane = 0;

            // Increment the number of cars
            numCars++;

            // Check if all cars have passed through all road segments
            if (numCars == 10) {
                break;
            }
        }
    }

    return 0;
}