//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#define SIDE_COUNT 6
#define DICE_COUNT 3

typedef struct Dice {
    int sides;
    int value;
} Dice;

void Dice_roll(Dice *dice) {
    dice->value = rand() % dice->sides + 1;
}

void print_dice(const Dice *dice) {
    printf("D%d: %d\n", dice->sides, dice->value);
}

void roll_dice(Dice dice[DICE_COUNT]) {
    for (size_t i = 0; i < DICE_COUNT; ++i) {
        Dice_roll(&dice[i]);
    }
}

void print_dice_results(const Dice dice[DICE_COUNT], const char *prefix) {
    printf("%s", prefix);
    for (size_t i = 0; i < DICE_COUNT; ++i) {
        print_dice(&dice[i]);
    }
}

int main() {
    srand(time(NULL));

    Dice dice[DICE_COUNT];
    memset(dice, 0, sizeof(dice));

    for (size_t i = 0; i < SIDE_COUNT; ++i) {
        dice[0].sides = i + 1;
    }

    for (size_t d = 1; d < DICE_COUNT; ++d) {
        Dice temp;

        temp.sides = SIDE_COUNT;
        memcpy(&dice[d], &temp, sizeof(Dice));
    }

    roll_dice(dice);
    print_dice_results(dice, "Rolling Dices:\n");

    int total = 0;
    for (size_t i = 0; i < DICE_COUNT; ++i) {
        total += dice[i].value;
    }

    printf("Total: %d\n", total);

    return EXIT_SUCCESS;
}