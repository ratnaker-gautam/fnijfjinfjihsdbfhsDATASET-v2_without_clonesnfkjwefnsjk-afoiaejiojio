//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>

#define ALIEN_FREQUENCY 1000000
#define PROBABILITY_THRESHOLD 0.5
#define SAMPLES 1000000

typedef struct {
    double x;
    double y;
} Point;

bool random_point_inside_circle(Point center, double radius) {
    Point point;
    point.x = (double)rand() / RAND_MAX * 100;
    point.y = (double)rand() / RAND_MAX * 100;
    return sqrt(pow(point.x - center.x, 2) + pow(point.y - center.y, 2)) <= radius;
}

void signal_handler(int signal) {
    printf("Alien invasion detected!\n");
    exit(EXIT_FAILURE);
}

int main() {
    srand(time(NULL));
    signal(SIGINT, signal_handler);

    Point earth = {50, 50};
    int alien_count = 0;

    for (int i = 0; i < SAMPLES; i++) {
        Point probe = {(double)rand() / RAND_MAX * 100, (double)rand() / RAND_MAX * 100};
        if (random_point_inside_circle(earth, 10)) {
            alien_count++;
        }
    }

    double probability = (double)alien_count / SAMPLES;

    if (probability > PROBABILITY_THRESHOLD) {
        printf("Alien invasion imminent! Probability: %.2f\n", probability);
        signal(SIGINT, signal_handler);
    } else {
        printf("No alien invasion detected. Probability: %.2f\n", probability);
    }

    return EXIT_SUCCESS;
}