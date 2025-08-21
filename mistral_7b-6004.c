//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM_ALIENS 10
#define NUM_SIGNALS 5

typedef struct {
    int x, y;
} Point;

typedef struct {
    int signal, probability;
    Point position;
} AlienSignal;

AlienSignal signals[NUM_SIGNALS] = {
    {5, 3, 7, 23},
    {8, 6, 4, 15},
    {2, 9, 11, 19},
    {7, 5, 9, 21},
    {4, 8, 1, 17}
};

Point randomPoint() {
    Point point;
    srand(time(NULL));
    point.x = rand() % 10;
    point.y = rand() % 10;
    return point;
}

int calculateProbability(AlienSignal signal) {
    int totalProbability = 0;
    for (int i = 0; i < NUM_ALIENS; i++) {
        Point alienPosition = randomPoint();
        int distance = sqrt(pow(alienPosition.x - signal.position.x, 2) + pow(alienPosition.y - signal.position.y, 2));
        totalProbability += signal.probability / (distance + 1);
    }
    return totalProbability;
}

int main() {
    int totalProbability = 0;
    for (int i = 0; i < NUM_SIGNALS; i++) {
        AlienSignal signal = signals[i];
        int probability = calculateProbability(signal);
        printf("Signal %d probability: %d\n", i+1, probability);
        totalProbability += probability;
    }
    printf("Total probability of invasion: %d\n", totalProbability);
    return 0;
}