//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ATTEMPTS 1000
#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 100000
#define EARTH_CIVILIZATIONS 1
#define PROBABILITY_THRESHOLD 0.01

struct Civilization {
    int id;
    int technology_level;
};

struct Civilization civilizations[MAX_CIVILIZATIONS];
int num_civilizations;

double get_random_number() {
    return rand() / (double) RAND_MAX;
}

int get_random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void generate_civilizations() {
    num_civilizations = get_random_int(1, MAX_CIVILIZATIONS);

    for (int i = 0; i < num_civilizations; i++) {
        civilizations[i].id = i;
        civilizations[i].technology_level = get_random_int(1, 10);
    }
}

int main() {
    srand(time(NULL));

    generate_civilizations();

    int num_attempts = 0;
    while (num_attempts < MAX_ATTEMPTS && civilizations[0].technology_level < 9) {
        num_attempts++;

        int num_successful_attempts = 0;
        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].technology_level >= 9) {
                num_successful_attempts++;
            }
        }

        double probability = ((double) num_successful_attempts / num_civilizations) * 100.0;

        if (probability >= PROBABILITY_THRESHOLD) {
            printf("Alien invasion is imminent in %d years!\n", MAX_YEARS - num_attempts);
            break;
        }
    }

    if (num_attempts == MAX_ATTEMPTS) {
        printf("No alien invasion detected.\n");
    }

    return 0;
}