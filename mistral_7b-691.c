//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int sides;
    char symbol;
} DiceType;

void print_dice(DiceType dice) {
    int roll = rand() % dice.sides + 1;
    printf("%c %d\n", dice.symbol, roll);
}

void roll_dice(DiceType* dice, int num_dice, int* rolls, int* sum, int* count) {
    for (int i = 0; i < num_dice; i++) {
        print_dice(dice[i]);
        rolls[i] = rand() % dice[i].sides + 1;
        printf("Rolled a %d\n", rolls[i]);
        *sum += rolls[i];
        (*count)++;
    }
}

void init_dice(DiceType* dice, int num_dice, int size) {
    for (int i = 0; i < num_dice; i++) {
        dice[i].sides = size;
        if (size < 2 || size > 100) {
            printf("Error: Invalid number of dice faces. Must be between 2 and 100.\n");
            exit(1);
        }
        dice[i].symbol = 'D' + i;
    }
}

int main() {
    srand(time(NULL));

    int num_dice = 3;
    int dice_sides = 6;

    DiceType dice[num_dice];
    int rolls[num_dice];
    int sum = 0;
    int count = 0;

    init_dice(dice, num_dice, dice_sides);

    roll_dice(dice, num_dice, rolls, &sum, &count);

    printf("Sum of rolls: %d\n", sum);
    printf("Average of rolls: %.2f\n", (float)sum / count);

    return 0;
}