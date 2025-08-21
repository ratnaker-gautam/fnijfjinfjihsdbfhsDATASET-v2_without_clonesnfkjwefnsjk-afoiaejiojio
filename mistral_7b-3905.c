//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ALIEN_SHAPES 5
#define MAX_ALIENS 100
#define PROBABILITY_THRESHOLD 0.5

typedef struct {
    int shape;
    double probability;
} Alien;

Alien aliens[ALIEN_SHAPES] = {
    {1, 0.3},
    {2, 0.1},
    {3, 0.2},
    {4, 0.4},
    {5, 0.1}
};

void print_alien(Alien alien) {
    switch (alien.shape) {
        case 1:
            printf("Shape-shifter 1\n");
            break;
        case 2:
            printf("Shape-shifter 2\n");
            break;
        case 3:
            printf("Shape-shifter 3\n");
            break;
        case 4:
            printf("Shape-shifter 4\n");
            break;
        case 5:
            printf("Shape-shifter 5\n");
            break;
        default:
            printf("Unknown shape-shifter\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    int num_aliens = 0;
    int shape = 0;
    double total_probability = 0.0;

    printf("Calculating Alien Invasion Probability...\n");

    while (total_probability < PROBABILITY_THRESHOLD) {
        Alien alien = aliens[rand() % ALIEN_SHAPES];

        if (alien.probability > total_probability) {
            num_aliens++;
            total_probability += alien.probability;
            shape = alien.shape;
        }
    }

    printf("Aliens of shape %d will invade (%d in total).\n", shape, num_aliens);

    return 0;
}