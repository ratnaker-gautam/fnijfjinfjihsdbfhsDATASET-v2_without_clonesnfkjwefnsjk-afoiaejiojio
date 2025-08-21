//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: romantic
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

void init_die(Die *die, int num_sides) {
    die->num_sides = num_sides;
    die->value = rand() % num_sides + 1;
}

void init_roll(Roll *roll, int num_dice, int num_sides) {
    roll->num_dice = num_dice;
    for (int i = 0; i < num_dice; i++) {
        init_die(&roll->dice[i], num_sides);
    }
}

void roll_dice(Roll *roll) {
    for (int i = 0; i < roll->num_dice; i++) {
        roll->dice[i].value = rand() % roll->dice[i].num_sides + 1;
    }
}

void print_roll(Roll *roll) {
    for (int i = 0; i < roll->num_dice; i++) {
        printf("%d", roll->dice[i].value);
        if (i!= roll->num_dice - 1) {
            printf(" + ");
        }
    }
    printf(" = %d\n", roll->dice[0].value + roll->dice[1].value);
}

int main() {
    srand(time(NULL));

    Roll my_roll, your_roll;

    init_roll(&my_roll, 6, 6);
    init_roll(&your_roll, 6, 6);

    printf("My roll:\n");
    print_roll(&my_roll);
    printf("Your roll:\n");
    print_roll(&your_roll);

    return 0;
}