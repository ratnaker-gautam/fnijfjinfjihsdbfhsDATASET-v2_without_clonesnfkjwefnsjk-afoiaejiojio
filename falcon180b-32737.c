//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 1000
#define PROBABILITY_THRESHOLD 0.5
#define CIVILIZATION_NAME_LENGTH 50

typedef struct {
    char name[CIVILIZATION_NAME_LENGTH];
    int age;
    int technological_level;
} Civilization;

int num_civilizations = 0;
Civilization civilizations[MAX_CIVILIZATIONS];

void init_civilizations() {
    num_civilizations = 0;
    for (int i = 0; i < MAX_CIVILIZATIONS; i++) {
        civilizations[i].age = 0;
        civilizations[i].technological_level = 0;
        strcpy(civilizations[i].name, "");
    }
}

void add_civilization(const char* name, int age, int technological_level) {
    if (num_civilizations >= MAX_CIVILIZATIONS) {
        printf("Error: too many civilizations\n");
        return;
    }

    strncpy(civilizations[num_civilizations].name, name, CIVILIZATION_NAME_LENGTH - 1);
    civilizations[num_civilizations].age = age;
    civilizations[num_civilizations].technological_level = technological_level;

    num_civilizations++;
}

double calculate_probability(int num_years) {
    double probability = 0.0;
    for (int i = 0; i < num_civilizations; i++) {
        double civilization_probability = 1.0 / pow(1.0 + civilizations[i].age, civilizations[i].technological_level);
        probability += civilization_probability;
    }

    probability /= num_civilizations;

    if (probability >= PROBABILITY_THRESHOLD) {
        printf("Alien invasion is imminent!\n");
    } else {
        printf("No alien invasion detected.\n");
    }

    return probability;
}

int main() {
    srand(time(NULL));

    init_civilizations();

    add_civilization("Humanity", 2021, 7);
    add_civilization("Klingons", 3000, 9);
    add_civilization("Vulcans", 4000, 8);

    int num_years = rand() % MAX_YEARS + 1;
    double probability = calculate_probability(num_years);

    return 0;
}