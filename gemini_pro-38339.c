//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 1000  // in meters
#define NUM_VEHICLES 100  // number of vehicles
#define MAX_SPEED 100     // in km/h
#define MIN_SPEED 20      // in km/h
#define LANE_WIDTH 3.5    // in meters
#define NUM_LANES 3       // number of lanes

typedef struct {
    int id;
    int lane;
    int position;  // in meters
    int speed;     // in km/h
} Vehicle;

// create a vehicle
Vehicle create_vehicle(int id, int lane, int position, int speed) {
    Vehicle vehicle;
    vehicle.id = id;
    vehicle.lane = lane;
    vehicle.position = position;
    vehicle.speed = speed;
    return vehicle;
}

// update the position of a vehicle
void update_vehicle(Vehicle *vehicle) {
    // calculate the distance traveled in one second
    int distance = vehicle->speed * 1000 / 3600;  // convert to meters per second

    // update the position of the vehicle
    vehicle->position += distance;

    // wrap around if the vehicle reaches the end of the road
    if (vehicle->position > ROAD_LENGTH) {
        vehicle->position -= ROAD_LENGTH;
    }
}

// check if two vehicles are colliding
int is_colliding(Vehicle *vehicle1, Vehicle *vehicle2) {
    // check if the vehicles are in the same lane
    if (vehicle1->lane != vehicle2->lane) {
        return 0;
    }

    // check if the vehicles are close enough to each other
    int distance = vehicle1->position - vehicle2->position;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance < LANE_WIDTH) {
        return 1;
    }

    return 0;
}

// simulate the traffic flow
void simulate_traffic_flow(Vehicle *vehicles, int num_vehicles) {
    // initialize the random number generator
    srand(time(NULL));

    // simulate the traffic flow for one second
    for (int i = 0; i < num_vehicles; i++) {
        // update the position of the vehicle
        update_vehicle(&vehicles[i]);

        // check if the vehicle is colliding with any other vehicle
        for (int j = 0; j < num_vehicles; j++) {
            if (i == j) {
                continue;
            }
            if (is_colliding(&vehicles[i], &vehicles[j])) {
                // the vehicles have collided, so stop the simulation
                printf("Collision detected between vehicles %d and %d!\n", vehicles[i].id, vehicles[j].id);
                return;
            }
        }

        // check if the vehicle is at the end of the road
        if (vehicles[i].position >= ROAD_LENGTH) {
            // the vehicle has reached the end of the road, so remove it from the simulation
            for (int j = i; j < num_vehicles - 1; j++) {
                vehicles[j] = vehicles[j + 1];
            }
            num_vehicles--;
        }
    }

    // sleep for one second
    sleep(1);

    // simulate the traffic flow again
    simulate_traffic_flow(vehicles, num_vehicles);
}

int main() {
    // create the vehicles
    Vehicle vehicles[NUM_VEHICLES];
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // generate a random lane, position, and speed for the vehicle
        int lane = rand() % NUM_LANES;
        int position = rand() % ROAD_LENGTH;
        int speed = MIN_SPEED + (rand() % (MAX_SPEED - MIN_SPEED));
        vehicles[i] = create_vehicle(i, lane, position, speed);
    }

    // simulate the traffic flow
    simulate_traffic_flow(vehicles, NUM_VEHICLES);

    return 0;
}