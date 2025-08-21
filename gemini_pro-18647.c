//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 1000

typedef struct {
    char name[32]; //Planet's name
    float x, y, z; //Planet's coordinates
    int num_moons; //Number of moons
    struct moon {
        char name[32]; //Moon's name
        float x, y, z; //Moon's coordinates
    } moons[10]; //Maximum of 10 moons per planet
} planet;

typedef struct {
    char name[32]; //Star's name
    float x, y, z; //Star's coordinates
    int num_planets; //Number of planets
    planet planets[10]; //Maximum of 10 planets per star
} star;

//Function to generate a random planet
planet generate_planet() {
    planet p;
    sprintf(p.name, "Planet-%d", rand() % 100);
    p.x = ((2.0 * rand()) / RAND_MAX) - 1.0;
    p.y = ((2.0 * rand()) / RAND_MAX) - 1.0;
    p.z = ((2.0 * rand()) / RAND_MAX) - 1.0;
    p.num_moons = rand() % 10;
    for (int i = 0; i < p.num_moons; i++) {
        sprintf(p.moons[i].name, "Moon-%d", rand() % 100);
        p.moons[i].x = ((2.0 * rand()) / RAND_MAX) - 1.0;
        p.moons[i].y = ((2.0 * rand()) / RAND_MAX) - 1.0;
        p.moons[i].z = ((2.0 * rand()) / RAND_MAX) - 1.0;
    }
    return p;
}

//Function to generate a random star
star generate_star() {
    star s;
    sprintf(s.name, "Star-%d", rand() % 1000);
    s.x = ((2.0 * rand()) / RAND_MAX) - 1.0;
    s.y = ((2.0 * rand()) / RAND_MAX) - 1.0;
    s.z = ((2.0 * rand()) / RAND_MAX) - 1.0;
    s.num_planets = rand() % 10;
    for (int i = 0; i < s.num_planets; i++) {
        s.planets[i] = generate_planet();
    }
    return s;
}

//Function to print a planet
void print_planet(planet p) {
    printf("Name: %s\n", p.name);
    printf("Coordinates: (%.2f, %.2f, %.2f)\n", p.x, p.y, p.z);
    printf("Number of moons: %d\n", p.num_moons);
    for (int i = 0; i < p.num_moons; i++) {
        printf("Moon %d:\n", i + 1);
        printf("  Name: %s\n", p.moons[i].name);
        printf("  Coordinates: (%.2f, %.2f, %.2f)\n", p.moons[i].x, p.moons[i].y, p.moons[i].z);
    }
}

//Function to print a star
void print_star(star s) {
    printf("Name: %s\n", s.name);
    printf("Coordinates: (%.2f, %.2f, %.2f)\n", s.x, s.y, s.z);
    printf("Number of planets: %d\n", s.num_planets);
    for (int i = 0; i < s.num_planets; i++) {
        printf("Planet %d:\n", i + 1);
        print_planet(s.planets[i]);
    }
}

int main() {
    srand(time(NULL));

    //Generate a random star system
    star system = generate_star();

    //Print the star system
    print_star(system);

    return 0;
}