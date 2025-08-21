//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UNIVERSE_SIZE 10000
#define SHIP_SPEED 100
#define MAX_PLANETS 100
#define MAX_STATIONS 100
#define MAX_SHIPS 100

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int radius;
    int resources;
} planet;

typedef struct {
    point pos;
    int dock_capacity;
    int repair_capacity;
    int refuel_capacity;
} station;

typedef struct {
    point pos;
    int speed;
    int shields;
    int weapons;
    int fuel;
} ship;

planet planets[MAX_PLANETS];
station stations[MAX_STATIONS];
ship ships[MAX_SHIPS];

int num_planets = 0;
int num_stations = 0;
int num_ships = 0;

void generate_universe() {
    srand(time(NULL));

    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        for (int j = 0; j < UNIVERSE_SIZE; j++) {
            if (rand() % 100 < 10) {
                planets[num_planets].pos.x = i;
                planets[num_planets].pos.y = j;
                planets[num_planets].radius = rand() % 100 + 100;
                planets[num_planets].resources = rand() % 1000 + 1000;
                num_planets++;
            } else if (rand() % 100 < 5) {
                stations[num_stations].pos.x = i;
                stations[num_stations].pos.y = j;
                stations[num_stations].dock_capacity = rand() % 10 + 1;
                stations[num_stations].repair_capacity = rand() % 10 + 1;
                stations[num_stations].refuel_capacity = rand() % 10 + 1;
                num_stations++;
            } else if (rand() % 100 < 1) {
                ships[num_ships].pos.x = i;
                ships[num_ships].pos.y = j;
                ships[num_ships].speed = rand() % 100 + 100;
                ships[num_ships].shields = rand() % 100 + 100;
                ships[num_ships].weapons = rand() % 100 + 100;
                ships[num_ships].fuel = rand() % 100 + 100;
                num_ships++;
            }
        }
    }
}

void print_universe() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet at (%d, %d) with radius %d and resources %d\n", planets[i].pos.x, planets[i].pos.y, planets[i].radius, planets[i].resources);
    }

    for (int i = 0; i < num_stations; i++) {
        printf("Station at (%d, %d) with dock capacity %d, repair capacity %d, and refuel capacity %d\n", stations[i].pos.x, stations[i].pos.y, stations[i].dock_capacity, stations[i].repair_capacity, stations[i].refuel_capacity);
    }

    for (int i = 0; i < num_ships; i++) {
        printf("Ship at (%d, %d) with speed %d, shields %d, weapons %d, and fuel %d\n", ships[i].pos.x, ships[i].pos.y, ships[i].speed, ships[i].shields, ships[i].weapons, ships[i].fuel);
    }
}

int main() {
    generate_universe();
    print_universe();

    return 0;
}