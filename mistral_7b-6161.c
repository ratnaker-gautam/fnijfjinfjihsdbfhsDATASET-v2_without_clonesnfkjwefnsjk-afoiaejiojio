//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_STARS 10000000
#define ALIEN_PROBABILITY 0.00001
#define MIN_EARTH_DISTANCE 5
#define MAX_EARTH_DISTANCE 10
#define NUM_EARTHS 10

typedef struct {
    double x;
    double y;
} Star;

Star stars[MAX_STARS];
int num_stars = 0;

void calculate_probability() {
    int num_aliens = 0;
    double total_distance = 0;

    for (int i = 0; i < num_stars; i++) {
        double distance_to_earth = sqrt(pow(stars[i].x, 2) + pow(stars[i].y, 2));

        if (distance_to_earth >= MIN_EARTH_DISTANCE && distance_to_earth <= MAX_EARTH_DISTANCE) {
            total_distance += distance_to_earth;
            if (rand() % 100000 < ALIEN_PROBABILITY * 100000) {
                num_aliens++;
            }
        }
    }

    double probability = (double) num_aliens / NUM_EARTHS;
    printf("Alien invasion probability: %.4f\n", probability);
}

void generate_stars() {
    srand(time(NULL));

    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].x = (double) rand() / RAND_MAX * 100;
        stars[i].y = (double) rand() / RAND_MAX * 100;
        num_stars++;

        if (num_stars == NUM_EARTHS) {
            break;
        }
    }
}

int main() {
    generate_stars();
    calculate_probability();

    return 0;
}