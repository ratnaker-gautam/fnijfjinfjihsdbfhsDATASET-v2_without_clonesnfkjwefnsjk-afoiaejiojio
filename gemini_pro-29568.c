//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Colorful Celestial Bodies
#define SUN_COLOR "\033[93m"
#define MERCURY_COLOR "\033[95m"
#define VENUS_COLOR "\033[92m"
#define EARTH_COLOR "\033[96m"
#define MARS_COLOR "\033[91m"
#define JUPITER_COLOR "\033[94m"
#define SATURN_COLOR "\033[93m"
#define URANUS_COLOR "\033[95m"
#define NEPTUNE_COLOR "\033[92m"

// Planet Parameters
typedef struct {
    char *name;
    char *color;
    double mass, radius, dist_from_sun, speed;
} Planet;

// Create our cheerful solar system!
Planet planets[] = {
    {"Sun", SUN_COLOR, 1.989e30, 696340, 0, 0},
    {"Mercury", MERCURY_COLOR, 3.301e23, 2440.5, 57.9e9, 47.4e3},
    {"Venus", VENUS_COLOR, 4.867e24, 6051.8, 108.2e9, 35.0e3},
    {"Earth", EARTH_COLOR, 5.972e24, 6378.1, 149.6e9, 29.8e3},
    {"Mars", MARS_COLOR, 6.417e23, 3396.2, 227.9e9, 24.1e3},
    {"Jupiter", JUPITER_COLOR, 1.899e27, 71492, 778.5e9, 13.1e3},
    {"Saturn", SATURN_COLOR, 5.685e26, 60268, 1.43e12, 9.7e3},
    {"Uranus", URANUS_COLOR, 8.683e25, 25559, 2.87e12, 6.8e3},
    {"Neptune", NEPTUNE_COLOR, 1.024e26, 24764, 4.50e12, 5.4e3}
};

// Celestial Calculations
void calculate_position(Planet *planet, double time) {
    double angle = time * planet->speed / planet->dist_from_sun;
    planet->dist_from_sun = planet->dist_from_sun * cos(angle);
}

// Print the Colorful Cosmos
void print_solar_system(Planet *planets, int num_planets, double time) {
    for (int i = 0; i < num_planets; i++) {
        calculate_position(&planets[i], time);
        // Draw the planet in its vibrant color
        printf("%s", planets[i].color);
        for (int j = 0; j < planets[i].dist_from_sun / 1e9; j++) {
            printf(" ");
        }
        printf("o\033[0m");
    }
    printf("\n");
}

int main() {
    // Watch the solar system dance for 1000 seconds
    for (double i = 0; i < 1000; i++) {
        print_solar_system(planets, sizeof(planets) / sizeof(planets[0]), i);
    }
    return 0;
}