//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 1000
#define MAX_DICE 1000

typedef struct {
    int sides;
    int value;
} Die;

typedef struct {
    Die dice[MAX_DICE];
    int num_dice;
} Roll;

void init_die(Die* die, int sides, int value) {
    die->sides = sides;
    die->value = value;
}

void init_roll(Roll* roll, int num_dice) {
    roll->num_dice = num_dice;
    for (int i = 0; i < num_dice; i++) {
        init_die(&roll->dice[i], 6, 1);
    }
}

void roll_dice(Roll* roll) {
    srand(time(NULL));
    for (int i = 0; i < roll->num_dice; i++) {
        roll->dice[i].value = rand() % roll->dice[i].sides + 1;
    }
}

void print_roll(Roll* roll) {
    for (int i = 0; i < roll->num_dice; i++) {
        printf("%d", roll->dice[i].value);
        if (i < roll->num_dice - 1) {
            printf(" + ");
        }
    }
    printf(" = %d\n", roll->dice[0].value);
}

int main() {
    Roll roll;
    init_roll(&roll, 2);
    init_die(&roll.dice[0], 6, 1);
    init_die(&roll.dice[1], 20, 1);

    roll_dice(&roll);
    print_roll(&roll);

    return 0;
}