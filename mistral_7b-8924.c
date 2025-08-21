//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 10
#define NUM_FACTORS 5

typedef struct {
    char name[20];
    double value;
} Factor;

typedef struct {
    char name[20];
    double weight;
    Factor factors[NUM_FACTORS];
} Planet;

Planet earth = {
    .name = "Earth",
    .weight = 1.0,
};

Planet planets[NUM_PLANETS] = {
    {
        .name = "Mars",
        .weight = 0.1,
        .factors = {
            { .name = "Water presence", .value = 0.5 },
            { .name = "Average temperature", .value = 25 },
            { .name = "Distance from sun", .value = 1.5 },
            { .name = "Atmosphere composition", .value = 0.8 },
            { .name = "Presence of intelligent life", .value = 0.3 }
        }
    },
    {
        .name = "Jupiter",
        .weight = 0.3,
        .factors = {
            { .name = "Water presence", .value = 1.0 },
            { .name = "Average temperature", .value = -100 },
            { .name = "Distance from sun", .value = 5.2 },
            { .name = "Atmosphere composition", .value = 0.9 },
            { .name = "Presence of intelligent life", .value = 0.0 }
        }
    },
    // Add more planets here...
};

double calculate_probability(Planet planet) {
    double total_weight = 0.0;
    double sum = 0.0;

    for (int i = 0; i < NUM_FACTORS; i++) {
        total_weight += planet.weight;
        sum += planet.weight * planet.factors[i].value;
    }

    return sum / total_weight;
}

int main() {
    srand(time(NULL));

    double earth_probability = calculate_probability(earth);
    printf("The probability of Earth being invaded based on collected data is: %.2f\n", earth_probability);

    int invade = rand() % 100 < earth_probability * 10;

    if (invade) {
        printf("We are coming to invade Earth!\n");
    } else {
        printf("Earth is safe for now.\n");
    }

    return 0;
}