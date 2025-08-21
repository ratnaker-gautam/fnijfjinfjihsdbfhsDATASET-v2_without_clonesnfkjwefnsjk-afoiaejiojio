//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 10.0

typedef struct {
    double distance;
    double orbit_radius;
    double angle;
    const char *name;
    char personality; // A surreal twist
} Planet;

Planet solar_system[NUM_PLANETS];

void initialize_planets() {
    solar_system[0] = (Planet){0.0, 0.0, 0.0, "Mercury", 'A'};
    solar_system[1] = (Planet){57.91, 0.38, 0.0, "Venus", 'B'};
    solar_system[2] = (Planet){108.21, 1.0, 0.0, "Earth", 'C'};
    solar_system[3] = (Planet){227.92, 1.52, 0.0, "Mars", 'D'};
    solar_system[4] = (Planet){778.57, 11.21, 0.0, "Jupiter", 'E'};
    solar_system[5] = (Planet){1427.0, 9.45, 0.0, "Saturn", 'F'};
    solar_system[6] = (Planet){2871.0, 19.18, 0.0, "Uranus", 'G'};
    solar_system[7] = (Planet){4495.1, 38.44, 0.0, "Neptune", 'H'};
}

void update_planet_positions(double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system[i].angle = fmod(solar_system[i].angle + (time / solar_system[i].orbit_radius) * 2 * M_PI, 2 * M_PI);
    }
}

void draw_solar_system() {
    system("clear");

    printf("                        🌌\n");
    printf("                    🌞 {\n");
    printf("                     !/|\n");
    printf("                    O--O\n");
    printf("                    \\_/\n");
    printf("                        |    The Great Cosmic Jester\n");
    printf("                      ~^~\n");
  
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = solar_system[i].distance * cos(solar_system[i].angle);
        double y = solar_system[i].distance * sin(solar_system[i].angle);

        printf("  %s ( %c ) at (%.2lf, %.2lf) - Orbiting in a Dance of Chaos\n", 
               solar_system[i].name, solar_system[i].personality, x, y);
    }
    printf("                       ~~~~~~~~\n");
}

void whimsical_reality_check() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (solar_system[i].personality == 'A') {
            printf("Mercury whispers to the sun: \"Time flows backwards when the moon is a pancake.\"\n");
        } else if (solar_system[i].personality == 'B') {
            printf("Venus dresses in clouds of chocolate, swaying to the rhythm of a tango.\n");
        } else if (solar_system[i].personality == 'C') {
            printf("Earth sighs deeply, contemplating the myriad of voices lost in the ocean's embrace.\n");
        } else if (solar_system[i].personality == 'D') {
            printf("Mars battles with shadows of its past in a storm of crimson dust.\n");
        } else if (solar_system[i].personality == 'E') {
            printf("Jupiter laughs thunderously, casting dreams into swirling storms.\n");
        } else if (solar_system[i].personality == 'F') {
            printf("Saturn dances elegantly, rings of ice serenading the reluctant stars.\n");
        } else if (solar_system[i].personality == 'G') {
            printf("Uranus spins with a jester's flair, mischievously clinking the stars.\n");
        } else if (solar_system[i].personality == 'H') {
            printf("Neptune sings melancholic melodies, drowning the universe in whispers of blue.\n");
        }
    }
}

int main() {
    double time = 0;
    initialize_planets();

    while (1) {
        update_planet_positions(time);
        draw_solar_system();
        whimsical_reality_check();

        time += 0.1; // Increment time 
        usleep(500000); // Sleep for half a second
    }

    return 0;
}