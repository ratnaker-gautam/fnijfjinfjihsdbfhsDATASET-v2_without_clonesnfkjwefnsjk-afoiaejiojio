//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 1000

// Struct to hold civilization data
typedef struct {
    int population;
    int technology_level;
    int aggression;
    int exploration;
} Civilization;

// Global variables
int num_civilizations;
Civilization civilizations[MAX_CIVILIZATIONS];
int num_years;
double invasion_probability;

// Function prototypes
void generate_civilizations();
void simulate_years();
double calculate_invasion_probability();

int main() {
    srand(time(NULL));
    generate_civilizations();
    simulate_years();
    invasion_probability = calculate_invasion_probability();
    printf("Invasion probability: %.2f%%\n", invasion_probability * 100);
    return 0;
}

void generate_civilizations() {
    num_civilizations = rand() % MAX_CIVILIZATIONS + 1;
    for (int i = 0; i < num_civilizations; i++) {
        civilizations[i].population = rand() % 1000000 + 1;
        civilizations[i].technology_level = rand() % 10 + 1;
        civilizations[i].aggression = rand() % 10 + 1;
        civilizations[i].exploration = rand() % 10 + 1;
    }
}

void simulate_years() {
    num_years = rand() % MAX_YEARS + 1;
    for (int i = 0; i < num_years; i++) {
        for (int j = 0; j < num_civilizations; j++) {
            civilizations[j].population += rand() % 100000 - 50000;
            civilizations[j].technology_level += rand() % 5 - 2;
            civilizations[j].aggression += rand() % 5 - 2;
            civilizations[j].exploration += rand() % 5 - 2;
        }
    }
}

double calculate_invasion_probability() {
    double probability = 0;
    for (int i = 0; i < num_civilizations; i++) {
        if (civilizations[i].technology_level >= 8 && civilizations[i].aggression >= 8) {
            probability += civilizations[i].population / 1000000;
        }
    }
    return probability;
}