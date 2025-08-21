//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_PLANETS 100
#define MAX_DISTANCE 100000000

typedef struct {
    char name[50];
    int population;
    int technology_level;
    int distance_from_earth;
} Civilization;

Civilization civilizations[MAX_CIVILIZATIONS];
int num_civilizations = 0;

void generate_civilization() {
    civilizations[num_civilizations].population = rand() % 100000000;
    civilizations[num_civilizations].technology_level = rand() % 10;
    civilizations[num_civilizations].distance_from_earth = rand() % MAX_DISTANCE;
    strcpy(civilizations[num_civilizations].name, "Civilization ");
    int i = strlen(civilizations[num_civilizations].name);
    char letter = 'A' + rand() % 26;
    civilizations[num_civilizations].name[i] = letter;
    civilizations[num_civilizations].name[i+1] = '\0';
    num_civilizations++;
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_CIVILIZATIONS; i++) {
        generate_civilization();
    }
    int num_planets = rand() % MAX_PLANETS + 1;
    int num_inhabited_planets = 0;
    int num_inhabited_civilizations = 0;
    while (num_inhabited_planets < num_planets) {
        int j = rand() % num_civilizations;
        if (civilizations[j].population > 1000000 && civilizations[j].technology_level > 5) {
            civilizations[j].population -= 1000000;
            num_inhabited_civilizations++;
            num_inhabited_planets++;
        }
    }
    printf("There are %d civilizations within %d light years of Earth.\n", num_civilizations, MAX_DISTANCE);
    printf("There are %d inhabited planets and %d civilizations capable of interstellar travel.\n", num_planets, num_inhabited_civilizations);
    return 0;
}