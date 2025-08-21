//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define UNIVERSE_SIZE 1000000
#define MAX_CIVILIZATIONS 1000
#define MAX_TRIES 100000
#define PROBABILITY_THRESHOLD 0.01

struct civilization {
    int x, y, z;
    int technology_level;
};

int count_civilizations(struct civilization civilizations[], int num_civilizations) {
    int count = 0;
    for (int i = 0; i < num_civilizations; i++) {
        if (civilizations[i].technology_level >= 7) {
            count++;
        }
    }
    return count;
}

double calculate_probability(int num_civilizations, int num_advanced_civilizations) {
    return (double) num_advanced_civilizations / num_civilizations;
}

int main() {
    srand(time(NULL));

    struct civilization civilizations[MAX_CIVILIZATIONS];
    int num_civilizations = 0;

    for (int i = 0; i < MAX_CIVILIZATIONS; i++) {
        civilizations[i].x = rand() % UNIVERSE_SIZE;
        civilizations[i].y = rand() % UNIVERSE_SIZE;
        civilizations[i].z = rand() % UNIVERSE_SIZE;
        civilizations[i].technology_level = rand() % 10;
        num_civilizations++;
    }

    int num_advanced_civilizations = count_civilizations(civilizations, num_civilizations);
    double invasion_probability = calculate_probability(num_civilizations, num_advanced_civilizations);

    if (invasion_probability >= PROBABILITY_THRESHOLD) {
        printf("Alien invasion is highly probable!\n");
    } else {
        printf("Alien invasion is unlikely.\n");
    }

    return 0;
}