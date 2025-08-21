//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CROSSROADS 5
#define MAX_WAIT_TIME 3

// Define the structure of a road
typedef struct {
    int length;
    int speed_limit;
    int num_vehicles;
    int wait_time;
} Road;

// Define the structure of a crossroad
typedef struct {
    int num_roads;
    Road roads[MAX_ROADS];
} Crossroad;

// Function to initialize a road
void init_road(Road *road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    road->num_vehicles = 0;
    road->wait_time = 0;
}

// Function to initialize a crossroad
void init_crossroad(Crossroad *crossroad, int num_roads) {
    crossroad->num_roads = num_roads;
    for (int i = 0; i < num_roads; i++) {
        init_road(&crossroad->roads[i], 0, 0);
    }
}

// Function to add a vehicle to a road
void add_vehicle(Road *road) {
    road->num_vehicles++;
    road->wait_time = rand() % MAX_WAIT_TIME + 1;
}

// Function to remove a vehicle from a road
void remove_vehicle(Road *road) {
    road->num_vehicles--;
    road->wait_time = 0;
}

// Function to update the state of a road
void update_road(Road *road, int delta_time) {
    if (road->num_vehicles > 0) {
        road->wait_time--;
        if (road->wait_time == 0) {
            printf("A vehicle has passed through road %d.\n", road->length);
            remove_vehicle(road);
        }
    }
}

// Function to print the state of a road
void print_road(Road *road) {
    printf("Road %d: Length = %d, Speed Limit = %d, Vehicles = %d, Wait Time = %d\n",
           road->length, road->speed_limit, road->num_vehicles, road->wait_time);
}

// Function to print the state of a crossroad
void print_crossroad(Crossroad *crossroad) {
    printf("Crossroad: Num Roads = %d\n", crossroad->num_roads);
    for (int i = 0; i < crossroad->num_roads; i++) {
        print_road(&crossroad->roads[i]);
    }
}

// Function to simulate traffic flow for a given time
void simulate_traffic(Crossroad *crossroad, int simulation_time) {
    srand(time(NULL));
    init_crossroad(crossroad, MAX_ROADS);

    for (int i = 0; i < simulation_time; i++) {
        for (int j = 0; j < crossroad->num_roads; j++) {
            update_road(&crossroad->roads[j], 1);
        }
        printf("\n");
    }
}

int main() {
    Crossroad crossroads;
    simulate_traffic(&crossroads, 100);
    return 0;
}