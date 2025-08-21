//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROAD_LENGTH 100
#define MAX_NUM_VEHICLES 50
#define MAX_VEHICLE_SPEED 20
#define MAX_VEHICLE_LENGTH 5

typedef struct {
    int position;
    int speed;
    int length;
    int direction;
} Vehicle;

void init_road(Vehicle road[MAX_ROAD_LENGTH]) {
    for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
        road[i].position = -MAX_VEHICLE_LENGTH;
        road[i].speed = 0;
        road[i].length = 0;
        road[i].direction = 1;
    }
}

void add_vehicle(Vehicle road[MAX_ROAD_LENGTH], int num_vehicles, int vehicle_speed, int vehicle_length, int start_pos) {
    for (int i = 0; i < num_vehicles; i++) {
        road[start_pos + i * vehicle_length].speed = vehicle_speed;
        road[start_pos + i * vehicle_length].length = vehicle_length;
        road[start_pos + i * vehicle_length].direction = 1;
    }
}

void move_vehicles(Vehicle road[MAX_ROAD_LENGTH]) {
    for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
        if (road[i].speed > 0 && road[i].position < MAX_ROAD_LENGTH - road[i].length) {
            road[i].position += road[i].speed;
        } else if (road[i].speed < 0 && road[i].position > -MAX_VEHICLE_LENGTH) {
            road[i].position -= road[i].speed;
        }
    }
}

void print_road(Vehicle road[MAX_ROAD_LENGTH]) {
    for (int i = 0; i < MAX_ROAD_LENGTH; i++) {
        if (road[i].position >= 0 && road[i].position < MAX_ROAD_LENGTH) {
            printf(" %c ", 'A' + road[i].direction);
        } else {
            printf("   ");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Vehicle road[MAX_ROAD_LENGTH];
    init_road(road);

    add_vehicle(road, 5, 10, 5, 0);

    while (1) {
        system("clear");
        print_road(road);
        usleep(100000);
    }

    return 0;
}