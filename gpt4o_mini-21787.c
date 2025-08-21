//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHAPES 5

typedef struct {
    char name[20];
    float intelligence;
    float size;
    float speed;
    float technologyLevel;
} Alien;

void generateAliens(Alien aliens[], int count) {
    const char* shapes[MAX_SHAPES] = {"Insectoid", "Reptilian", "Humanoid", "Cephalopod", "Energy Being"};
    for (int i = 0; i < count; i++) {
        snprintf(aliens[i].name, sizeof(aliens[i].name), "%s", shapes[i % MAX_SHAPES]);
        aliens[i].intelligence = (float)(rand() % 101);
        aliens[i].size = (float)(rand() % 100 + 1);
        aliens[i].speed = (float)(rand() % 100 + 1);
        aliens[i].technologyLevel = (float)(rand() % 101);
    }
}

float calculateInvasionProbability(Alien alien) {
    return (alien.intelligence * 0.4) + (alien.speed * 0.3) + (alien.technologyLevel * 0.3);
}

void displayAlienInfo(Alien alien) {
    printf("Alien Shape: %s\n", alien.name);
    printf("Intelligence: %.2f\n", alien.intelligence);
    printf("Size: %.2f\n", alien.size);
    printf("Speed: %.2f\n", alien.speed);
    printf("Technology Level: %.2f\n", alien.technologyLevel);
    printf("Invasion Probability: %.2f%%\n\n", calculateInvasionProbability(alien));
}

void shapeShift(Alien* alien) {
    float randomFactor = ((float)rand() / RAND_MAX) * 20 - 10; // Random change in attributes
    alien->intelligence += randomFactor;
    alien->size += randomFactor;
    alien->speed += randomFactor;
    alien->technologyLevel += randomFactor;

    // Ensure attributes are within bounds
    if (alien->intelligence < 0) alien->intelligence = 0;
    if (alien->size < 1) alien->size = 1;
    if (alien->speed < 1) alien->speed = 1;
    if (alien->technologyLevel < 0) alien->technologyLevel = 0;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int alienCount = 5;

    Alien aliens[alienCount];
    generateAliens(aliens, alienCount);

    printf("Initial Alien Invasion Probabilities:\n");
    for (int i = 0; i < alienCount; i++) {
        displayAlienInfo(aliens[i]);
    }

    printf("Shapeshifting Aliens...\n");
    for (int i = 0; i < alienCount; i++) {
        shapeShift(&aliens[i]);
        displayAlienInfo(aliens[i]);
    }

    printf("Final probabilities of alien invasion:\n");
    for (int i = 0; i < alienCount; i++) {
        printf("Alien Type %s: Invasion Probability is %.2f%%\n", aliens[i].name, calculateInvasionProbability(aliens[i]));
    }

    return 0;
}