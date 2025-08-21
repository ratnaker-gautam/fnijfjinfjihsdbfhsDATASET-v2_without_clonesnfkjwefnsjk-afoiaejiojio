//MISTRAL-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    char name[30];
    double mass;
    double x, y, z;
} Planet;

Planet solar_system[10];

void init_solar_system() {
    solar_system[0].mass = 1.989e30;
    strcpy(solar_system[0].name, "Sun");
    solar_system[0].x = 0;
    solar_system[0].y = 0;
    solar_system[0].z = 0;

    for (int i = 1; i < 10; i++) {
        solar_system[i].mass = (rand() % 10 + 1) * 1e24;
        int j = rand() % 8;
        switch (j) {
            case 0:
                strcpy(solar_system[i].name, "Mercury");
                break;
            case 1:
                strcpy(solar_system[i].name, "Venus");
                break;
            case 2:
                strcpy(solar_system[i].name, "Earth");
                break;
            case 3:
                strcpy(solar_system[i].name, "Mars");
                break;
            case 4:
                strcpy(solar_system[i].name, "Jupiter");
                break;
            case 5:
                strcpy(solar_system[i].name, "Saturn");
                break;
            case 6:
                strcpy(solar_system[i].name, "Uranus");
                break;
            case 7:
                strcpy(solar_system[i].name, "Neptune");
                break;
        }
        solar_system[i].x = (double)(rand() % 10000 + 1) / 10000.0 * 30;
        solar_system[i].y = (double)(rand() % 10000 + 1) / 10000.0 * 30;
        solar_system[i].z = (double)(rand() % 10000 + 1) / 10000.0 * 30;
    }
}

void print_solar_system() {
    printf("\nSolar System:\n");
    for (int i = 0; i < 10; i++) {
        printf("\nName: %s", solar_system[i].name);
        printf("\nMass: %.2e kg", solar_system[i].mass);
        printf("\nPosition: (%.2f, %.2f, %.2f)", solar_system[i].x, solar_system[i].y, solar_system[i].z);
    }
}

int main() {
    srand(time(NULL));
    init_solar_system();
    print_solar_system();
    return 0;
}