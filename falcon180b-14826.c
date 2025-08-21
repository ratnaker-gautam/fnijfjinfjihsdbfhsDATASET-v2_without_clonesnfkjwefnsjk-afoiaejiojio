//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 1000
#define MAX_DICE 100

typedef struct {
    int sides;
    int value;
} die_t;

typedef struct {
    die_t dice[MAX_DICE];
    int num_dice;
} roll_t;

void init_die(die_t *die, int sides, int value) {
    die->sides = sides;
    die->value = value;
}

void init_roll(roll_t *roll, int num_dice) {
    roll->num_dice = num_dice;
    for (int i = 0; i < num_dice; i++) {
        init_die(&roll->dice[i], 6, 1);
    }
}

int roll_dice(roll_t *roll) {
    int total = 0;
    for (int i = 0; i < roll->num_dice; i++) {
        total += rand() % roll->dice[i].sides + 1;
    }
    return total;
}

int main() {
    srand(time(NULL));

    roll_t roll;
    init_roll(&roll, 2);

    int roll1 = roll_dice(&roll);
    int roll2 = roll_dice(&roll);

    printf("Roll 1: %d\n", roll1);
    printf("Roll 2: %d\n", roll2);

    return 0;
}