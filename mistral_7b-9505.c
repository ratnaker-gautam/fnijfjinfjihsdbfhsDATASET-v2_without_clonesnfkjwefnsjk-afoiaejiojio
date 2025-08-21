//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_DIE_SIDE 3
#define MAX_DIE_SIDE 6
#define NUM_DICE 5

typedef struct {
    int sides;
    int roll[NUM_DICE];
} DieSet;

void roll_dice(DieSet *ds) {
    int i, random;

    srand(time(NULL));

    for (i = 0; i < NUM_DICE; ++i) {
        random = rand() % (ds->sides + 1);
        ds->roll[i] = random;
    }
}

void print_result(const DieSet *ds) {
    int i;

    printf("Rolled %d %dx%d:\n", NUM_DICE, ds->sides, ds->sides);
    for (i = 0; i < NUM_DICE; ++i) {
        printf("Die %d rolled: %d\n", i + 1, ds->roll[i]);
    }

    int sum = 0;
    for (i = 0; i < NUM_DICE; ++i) {
        sum += ds->roll[i];
    }

    double average = (double) sum / NUM_DICE;
    printf("Total: %d\n", sum);
    printf("Average: %.2f\n", average);
}

int main() {
    DieSet ds = {MIN_DIE_SIDE, {0}};

    roll_dice(&ds);
    print_result(&ds);

    return 0;
}