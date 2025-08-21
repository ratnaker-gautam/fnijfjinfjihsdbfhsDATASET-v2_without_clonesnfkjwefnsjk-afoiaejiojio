//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_UFOS 100
#define NUM_CIRCLES 50
#define NUM_ANIMALS 1000
#define PROB_UFO 0.01
#define PROB_CIRCLE 0.001
#define PROB_ANIMAL 0.0001
#define PROB_INVASION 0.00001

typedef struct {
    int id;
    int x;
    int y;
} UFO;

typedef struct {
    int id;
    int x;
    int y;
} Animal;

typedef struct {
    int id;
    int x;
    int y;
} Circle;

UFO ufos[NUM_UFOS];
Animal animals[NUM_ANIMALS];
Circle circles[NUM_CIRCLES];

double calculate_probability() {
    int ufo_count = 0;
    int circle_count = 0;
    int animal_count = 0;
    double probability = 0.0;

    srand(time(NULL));

    for (int i = 0; i < NUM_UFOS; i++) {
        ufos[i].x = rand() % 100;
        ufos[i].y = rand() % 100;
        if (ufos[i].x < 50 && ufos[i].y < 50) {
            ufo_count++;
        }
    }

    for (int i = 0; i < NUM_CIRCLES; i++) {
        circles[i].x = rand() % 100;
        circles[i].y = rand() % 100;
        if (circles[i].x < 50 && circles[i].y < 50) {
            circle_count++;
        }
    }

    for (int i = 0; i < NUM_ANIMALS; i++) {
        animals[i].x = rand() % 100;
        animals[i].y = rand() % 100;
        if (animals[i].x < 50 && animals[i].y < 50) {
            animal_count++;
        }
    }

    probability = pow(PROB_UFO, ufo_count) * pow(PROB_CIRCLE, circle_count) * pow(PROB_ANIMAL, animal_count);

    return probability;
}

int main() {
    double invasion_probability = calculate_probability();

    if (invasion_probability >= PROB_INVASION) {
        printf("ALIEN INVASION PROBABILITY IS HIGH!\n");
        printf("Probability: %lf\n", invasion_probability);
    } else {
        printf("ALIEN INVASION PROBABILITY IS LOW.\n");
        printf("Probability: %lf\n", invasion_probability);
    }

    return 0;
}