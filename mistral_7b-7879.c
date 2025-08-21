//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI M_PI
#define EPSILON 0.001

typedef struct {
    double x;
    double y;
} Point;

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

double probability(int num_sightings, double average_distance, double detection_radius) {
    int num_detected = 0;
    int i;
    Point sightings[num_sightings];

    srand(time(NULL));

    for (i = 0; i < num_sightings; i++) {
        sightings[i].x = (double) rand() / RAND_MAX * 100;
        sightings[i].y = (double) rand() / RAND_MAX * 100;
    }

    for (i = 0; i < num_sightings; i++) {
        if (distance(sightings[i], (Point){50, 50}) < detection_radius) {
            num_detected++;
        }
    }

    double probability = pow(M_E, ((double) num_detected / num_sightings) * log(average_distance / detection_radius) / log(2));

    return probability;
}

int main() {
    int num_sightings;
    double average_distance;
    double detection_radius;

    printf("Enter number of sightings: ");
    scanf("%d", &num_sightings);

    printf("Enter average distance to sightings: ");
    scanf("%lf", &average_distance);

    printf("Enter detection radius: ");
    scanf("%lf", &detection_radius);

    double result = probability(num_sightings, average_distance, detection_radius);

    printf("Invasion probability: %.10f\n", result);

    return 0;
}