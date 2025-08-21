//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Star system struct
typedef struct {
    char name[32];
    int num_planets;
    int num_moons;
    int distance_from_sun; // in light years
} star_system;

// Planet struct
typedef struct {
    char name[32];
    int size; // in Earth masses
    int distance_from_star; // in AU
    int num_moons;
    int has_atmosphere;
} planet;

// Moon struct
typedef struct {
    char name[32];
    int size; // in Earth masses
    int distance_from_planet; // in lunar distances
    int has_atmosphere;
} moon;

// Generate a random star system
star_system generate_star_system() {
    star_system system;
    
    // Generate a random name
    sprintf(system.name, "Star System %d", rand() % 1000);
    
    // Generate a random number of planets
    system.num_planets = rand() % 10 + 1;
    
    // Generate a random number of moons
    system.num_moons = rand() % 100 + 1;
    
    // Generate a random distance from the sun
    system.distance_from_sun = rand() % 1000 + 1;
    
    return system;
}

// Generate a random planet
planet generate_planet(star_system system) {
    planet planet;
    
    // Generate a random name
    sprintf(planet.name, "Planet %d", rand() % 1000);
    
    // Generate a random size
    planet.size = rand() % 1000 + 1;
    
    // Generate a random distance from the star
    planet.distance_from_star = rand() % 100 + 1;
    
    // Generate a random number of moons
    planet.num_moons = rand() % 100 + 1;
    
    // Generate a random atmosphere
    planet.has_atmosphere = rand() % 2;
    
    return planet;
}

// Generate a random moon
moon generate_moon(planet planet) {
    moon moon;
    
    // Generate a random name
    sprintf(moon.name, "Moon %d", rand() % 1000);
    
    // Generate a random size
    moon.size = rand() % 1000 + 1;
    
    // Generate a random distance from the planet
    moon.distance_from_planet = rand() % 100 + 1;
    
    // Generate a random atmosphere
    moon.has_atmosphere = rand() % 2;
    
    return moon;
}

// Print the star system
void print_star_system(star_system system) {
    printf("Star System: %s\n", system.name);
    printf("Number of Planets: %d\n", system.num_planets);
    printf("Number of Moons: %d\n", system.num_moons);
    printf("Distance from Sun: %d light years\n", system.distance_from_sun);
    
    for (int i = 0; i < system.num_planets; i++) {
        planet planet = generate_planet(system);
        printf("\tPlanet: %s\n", planet.name);
        printf("\t\tSize: %d Earth masses\n", planet.size);
        printf("\t\tDistance from Star: %d AU\n", planet.distance_from_star);
        printf("\t\tNumber of Moons: %d\n", planet.num_moons);
        printf("\t\tHas Atmosphere: %s\n", planet.has_atmosphere ? "Yes" : "No");
        
        for (int j = 0; j < planet.num_moons; j++) {
            moon moon = generate_moon(planet);
            printf("\t\t\tMoon: %s\n", moon.name);
            printf("\t\t\t\tSize: %d Earth masses\n", moon.size);
            printf("\t\t\t\tDistance from Planet: %d lunar distances\n", moon.distance_from_planet);
            printf("\t\t\t\tHas Atmosphere: %s\n", moon.has_atmosphere ? "Yes" : "No");
        }
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));
    
    // Generate a random star system
    star_system system = generate_star_system();
    
    // Print the star system
    print_star_system(system);
    
    return 0;
}