//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_ROAD_LENGTH 100
#define MAX_SPEED 10

typedef struct {
    int x;
    int y;
    int speed;
} Vehicle;

typedef struct {
    int length;
    int num_vehicles;
    Vehicle vehicles[MAX_VEHICLES];
} Road;

void init_road(Road *road) {
    road->length = MAX_ROAD_LENGTH;
    road->num_vehicles = 0;
}

void add_vehicle(Road *road, Vehicle vehicle) {
    if (road->num_vehicles < MAX_VEHICLES) {
        road->vehicles[road->num_vehicles++] = vehicle;
    }
}

void update_road(Road *road) {
    for (int i = 0; i < road->num_vehicles; i++) {
        Vehicle *vehicle = &road->vehicles[i];

        // Update vehicle speed
        vehicle->speed += (rand() % 3) - 1;
        if (vehicle->speed < 0) {
            vehicle->speed = 0;
        } else if (vehicle->speed > MAX_SPEED) {
            vehicle->speed = MAX_SPEED;
        }

        // Update vehicle position
        vehicle->x += vehicle->speed;
        if (vehicle->x > road->length) {
            vehicle->x = 0;
        }
    }
}

void draw_road(Road *road) {
    for (int i = 0; i < road->length; i++) {
        char c = ' ';
        for (int j = 0; j < road->num_vehicles; j++) {
            Vehicle *vehicle = &road->vehicles[j];
            if (vehicle->x == i) {
                c = '#';
                break;
            }
        }
        printf("%c", c);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Road road;
    init_road(&road);

    // Add some vehicles to the road
    for (int i = 0; i < 10; i++) {
        Vehicle vehicle;
        vehicle.x = rand() % MAX_ROAD_LENGTH;
        vehicle.y = 0;
        vehicle.speed = rand() % MAX_SPEED;
        add_vehicle(&road, vehicle);
    }

    // Update the road and draw it to the console
    while (1) {
        update_road(&road);
        draw_road(&road);
    }

    return 0;
}