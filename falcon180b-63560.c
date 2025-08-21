//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 100
#define MAX_DICE 100

typedef struct {
    int num_sides;
    char name[20];
} Die;

typedef struct {
    Die dice[MAX_DICE];
    int num_dice;
} Roll;

void init_die(Die* die, int num_sides, char* name) {
    die->num_sides = num_sides;
    strcpy(die->name, name);
}

void init_roll(Roll* roll) {
    roll->num_dice = 0;
}

void add_die(Roll* roll, Die die) {
    if (roll->num_dice >= MAX_DICE) {
        printf("Cannot add more than %d dice.\n", MAX_DICE);
        return;
    }
    roll->dice[roll->num_dice++] = die;
}

int roll_dice(Roll roll) {
    srand(time(NULL));
    int total = 0;
    for (int i = 0; i < roll.num_dice; i++) {
        int value = rand() % roll.dice[i].num_sides + 1;
        printf("Rolling %d-sided die '%s': %d\n", roll.dice[i].num_sides, roll.dice[i].name, value);
        total += value;
    }
    return total;
}

int main() {
    Die d6 = {6, "6-sided"};
    Die d20 = {20, "20-sided"};
    Roll r = {{0}};

    init_die(&d6, 6, "6-sided");
    init_die(&d20, 20, "20-sided");

    add_die(&r, d6);
    add_die(&r, d20);

    int result = roll_dice(r);
    printf("Total result: %d\n", result);

    return 0;
}