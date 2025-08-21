//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 5
#define SIDES_PER_DICE 6
#define MIN_ROLL 1
#define MAX_ROLL NUM_DICE * SIDES_PER_DICE

void roll_dice(int dice[], int num_dice) {
    for (int i = 0; i < num_dice; i++) {
        dice[i] = rand() % (SIDES_PER_DICE + 1) + MIN_ROLL;
    }
}

void print_dice(const char* label, int dice[], int num_dice) {
    printf("%s: ", label);
    for (int i = 0; i < num_dice; i++) {
        printf("%d ", dice[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int dice[NUM_DICE];

    roll_dice(dice, NUM_DICE);
    print_dice("Rolled: ", dice, NUM_DICE);

    int total = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        total += dice[i];
    }

    printf("Total: %d\n", total);

    int sum_pairs = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        for (int j = i + 1; j < NUM_DICE; j++) {
            if (dice[i] == dice[j]) {
                sum_pairs++;
                break;
            }
        }
    }

    printf("Number of pairs: %d\n", sum_pairs);

    return 0;
}