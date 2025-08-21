//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define EARTH_DIAMETER 12742
#define ALien_DIAMETER 50
#define LIGHT_SPEED 299792458
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3;

Vector3 alien_position;
Vector3 earth_position;
Vector3 distance;
double probability;

void initialize_aliens() {
    alien_position.x = (double) rand() / RAND_MAX * 10000;
    alien_position.y = 50000;
    alien_position.z = (double) rand() / RAND_MAX * 10000;
}

void initialize_earth() {
    earth_position.x = 0;
    earth_position.y = 0;
    earth_position.z = 0;
}

void calculate_distance() {
    distance.x = alien_position.x - earth_position.x;
    distance.y = alien_position.y - earth_position.y;
    distance.z = alien_position.z - earth_position.z;

    probability = pow(M_PI, 2) * pow(pow(distance.x, 2) + pow(distance.y, 2) + pow(distance.z, 2), 0.5) / (4 * M_PI * pow(EARTH_DIAMETER / 2, 3) * pow(LIGHT_SPEED, 2));
}

void print_results() {
    printf("Alien Position: (%lf, %lf, %lf)\n", alien_position.x, alien_position.y, alien_position.z);
    printf("Earth Position: (0, 0, 0)\n");
    printf("Distance: (%lf, %lf, %lf)\n", distance.x, distance.y, distance.z);
    printf("Probability of Invasion: %.16f\n", probability);
}

int main() {
    srand(time(NULL));

    initialize_aliens();
    initialize_earth();
    calculate_distance();
    print_results();

    return 0;
}