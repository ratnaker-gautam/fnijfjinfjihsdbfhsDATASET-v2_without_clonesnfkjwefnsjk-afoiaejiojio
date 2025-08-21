//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 100
#define MAX_SHIPS 10

typedef struct {
    char name[20];
    int x;
    int y;
    int size;
} Planet;

typedef struct {
    char name[20];
    int x;
    int y;
    int size;
    int temperature;
} Star;

typedef struct {
    char name[20];
    int x;
    int y;
    int speed;
    int fuel;
} Ship;

Planet planets[MAX_PLANETS];
Star stars[MAX_STARS];
Ship ships[MAX_SHIPS];

int num_planets = 0;
int num_stars = 0;
int num_ships = 0;

void generate_planets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].size = rand() % 100;
    }
    num_planets = MAX_PLANETS;
}

void generate_stars() {
    for (int i = 0; i < MAX_STARS; i++) {
        sprintf(stars[i].name, "Star %d", i);
        stars[i].x = rand() % 1000;
        stars[i].y = rand() % 1000;
        stars[i].size = rand() % 100;
        stars[i].temperature = rand() % 10000;
    }
    num_stars = MAX_STARS;
}

void generate_ships() {
    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].speed = rand() % 100;
        ships[i].fuel = rand() % 1000;
    }
    num_ships = MAX_SHIPS;
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %s: (%d, %d), size %d\n", planets[i].name, planets[i].x, planets[i].y, planets[i].size);
    }
}

void print_stars() {
    for (int i = 0; i < num_stars; i++) {
        printf("Star %s: (%d, %d), size %d, temperature %d\n", stars[i].name, stars[i].x, stars[i].y, stars[i].size, stars[i].temperature);
    }
}

void print_ships() {
    for (int i = 0; i < num_ships; i++) {
        printf("Ship %s: (%d, %d), speed %d, fuel %d\n", ships[i].name, ships[i].x, ships[i].y, ships[i].speed, ships[i].fuel);
    }
}

int main() {
    srand(time(NULL));
    generate_planets();
    generate_stars();
    generate_ships();
    print_planets();
    print_stars();
    print_ships();
    return 0;
}