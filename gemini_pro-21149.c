//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_SHIPS 10

typedef struct {
    char name[20];
    int x;
    int y;
} planet;

typedef struct {
    char name[20];
    int x;
    int y;
    int speed;
    int range;
} ship;

planet planets[MAX_PLANETS];
ship ships[MAX_SHIPS];

int num_planets;
int num_ships;

void generate_planets() {
    for (int i = 0; i < num_planets; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
    }
}

void generate_ships() {
    for (int i = 0; i < num_ships; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].speed = rand() % 10 + 1;
        ships[i].range = rand() % 100 + 1;
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("%s (%d, %d)\n", planets[i].name, planets[i].x, planets[i].y);
    }
}

void print_ships() {
    for (int i = 0; i < num_ships; i++) {
        printf("%s (%d, %d) speed=%d range=%d\n", ships[i].name, ships[i].x, ships[i].y, ships[i].speed, ships[i].range);
    }
}

int main() {
    srand(time(NULL));

    num_planets = rand() % MAX_PLANETS + 1;
    num_ships = rand() % MAX_SHIPS + 1;

    generate_planets();
    generate_ships();

    print_planets();
    print_ships();

    return 0;
}