//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define MAX_VEHICLES 100

struct Vehicle {
    char name[MAX_BUFFER];
    int speed;
    int direction;
};

struct Vehicle vehicles[MAX_VEHICLES];
int num_vehicles = 0;

void add_vehicle(char *name, int speed, int direction) {
    strcpy(vehicles[num_vehicles].name, name);
    vehicles[num_vehicles].speed = speed;
    vehicles[num_vehicles].direction = direction;
    num_vehicles++;
}

void update_vehicles() {
    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].speed += rand() % 10 - 5;
        vehicles[i].direction += rand() % 10 - 5;
    }
}

void print_vehicles() {
    for (int i = 0; i < num_vehicles; i++) {
        printf("%s: speed = %d, direction = %d\n", vehicles[i].name, vehicles[i].speed, vehicles[i].direction);
    }
}

int main() {
    srand(time(NULL));

    add_vehicle("Car", 50, 90);
    add_vehicle("Bicycle", 20, 180);
    add_vehicle("Motorcycle", 80, 270);

    for (int i = 0; i < 100; i++) {
        update_vehicles();
        print_vehicles();
        sleep(1);
    }

    return 0;
}