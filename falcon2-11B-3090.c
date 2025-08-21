//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a vehicle
typedef struct {
    int id;
    int speed;
    int arrival_time;
} Vehicle;

// Structure to represent a road segment
typedef struct {
    int id;
    int length;
    int capacity;
    int current_vehicles;
} RoadSegment;

// Function to generate a random number between min and max (inclusive)
int random_number(int min, int max) {
    return (int)(rand() / (double)RAND_MAX * (max - min) + min);
}

// Function to simulate the traffic flow
void simulate_traffic_flow(int num_roads, RoadSegment* roads, Vehicle* vehicles, int num_vehicles) {
    srand(time(NULL));

    for (int i = 0; i < num_vehicles; i++) {
        int road_id = random_number(0, num_roads - 1);
        int arrival_time = random_number(0, 100);
        int speed = random_number(1, 10);

        vehicles[i].id = i;
        vehicles[i].speed = speed;
        vehicles[i].arrival_time = arrival_time;

        roads[road_id].current_vehicles++;
    }

    int num_processed = 0;
    while (num_processed < num_vehicles) {
        int next_arrival = 0;
        int next_vehicle_id = -1;

        for (int i = 0; i < num_roads; i++) {
            if (roads[i].current_vehicles > 0) {
                int current_arrival = vehicles[roads[i].current_vehicles - 1].arrival_time;

                if (current_arrival < next_arrival) {
                    next_arrival = current_arrival;
                    next_vehicle_id = roads[i].current_vehicles - 1;
                }
            }
        }

        if (next_vehicle_id!= -1) {
            int remaining_time = next_arrival - vehicles[next_vehicle_id].arrival_time;
            int distance_traveled = remaining_time * vehicles[next_vehicle_id].speed;

            int road_id = vehicles[next_vehicle_id].id % num_roads;
            roads[road_id].current_vehicles--;
            vehicles[next_vehicle_id].arrival_time = next_arrival + distance_traveled;
            vehicles[next_vehicle_id].id++;

            num_processed++;
        }
    }
}

int main() {
    int num_roads = 4;
    int num_vehicles = 100;

    RoadSegment roads[num_roads];
    Vehicle vehicles[num_vehicles];

    for (int i = 0; i < num_roads; i++) {
        roads[i].id = i;
        roads[i].length = random_number(1, 100);
        roads[i].capacity = random_number(1, 100);
    }

    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].id = i;
    }

    simulate_traffic_flow(num_roads, roads, vehicles, num_vehicles);

    for (int i = 0; i < num_vehicles; i++) {
        printf("Vehicle %d: ID %d, Arrival Time %d, Speed %d\n", i, vehicles[i].id, vehicles[i].arrival_time, vehicles[i].speed);
    }

    return 0;
}