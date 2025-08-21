//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 1000
#define MAX_DICE 100

typedef struct {
    int num_sides;
    int value;
} Die;

typedef struct {
    int num_dice;
    Die dice[MAX_DICE];
} Roll;

void init_die(Die *die, int num_sides, int value) {
    die->num_sides = num_sides;
    die->value = value;
}

void init_roll(Roll *roll, int num_dice) {
    roll->num_dice = num_dice;
    for (int i = 0; i < num_dice; i++) {
        init_die(&roll->dice[i], 6, 1);
    }
}

void roll_dice(Roll *roll) {
    srand(time(NULL));
    for (int i = 0; i < roll->num_dice; i++) {
        roll->dice[i].value = rand() % roll->dice[i].num_sides + 1;
    }
}

void print_roll(Roll *roll) {
    printf("Rolling %d dice...\n", roll->num_dice);
    for (int i = 0; i < roll->num_dice; i++) {
        printf("Die %d: %d\n", i + 1, roll->dice[i].value);
    }
    printf("Total: %d\n", roll->dice[0].value);
}

int main() {
    Roll roll;
    init_roll(&roll, 2);
    roll_dice(&roll);
    print_roll(&roll);

    return 0;
}