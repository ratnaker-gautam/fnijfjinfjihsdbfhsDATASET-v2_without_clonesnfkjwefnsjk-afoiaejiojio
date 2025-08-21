//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define DAYS_IN_YEAR 365.25
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

struct planet {
    char name[20];
    double distance;
    double speed;
};

void move_planet(struct planet *planet, double time) {
    double angle = 2 * PI / DAYS_IN_YEAR * time;
    double x = planet->distance * cos(angle);
    double y = planet->distance * sin(angle);
    planet->distance += planet->speed * time;
}

int main() {
    struct planet planets[] = {
        {"Mercury", 0.39, 47.87},
        {"Venus", 0.72, 35.02},
        {"Earth", 1.00, 29.78},
        {"Mars", 1.52, 24.13},
        {"Jupiter", 5.20, 13.07},
        {"Saturn", 9.58, 9.56},
        {"Uranus", 19.18, 6.81},
        {"Neptune", 30.07, 5.43}
    };

    int num_planets = sizeof(planets) / sizeof(struct planet);
    double time = 0;
    double dt = 1;

    while (1) {
        system("clear");
        printf("Solar System Simulation\n");
        for (int i = 0; i < num_planets; i++) {
            move_planet(&planets[i], dt);
            printf("%s: Distance = %.2f AU, Speed = %.2f km/s\n", planets[i].name, planets[i].distance, planets[i].speed);
        }
        printf("\nPress any key to continue...\n");
        getchar();
        time += dt;
        dt = dt / 2;
        if (dt < 0.0001) {
            dt = 0.0001;
        }
    }

    return 0;
}