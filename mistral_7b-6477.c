//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DICE 10
#define MAX_SIDES 6
#define MAX_ROLLS 100

typedef struct {
    int sides;
    int rolls[MAX_ROLLS];
    int total;
} Dice;

void initialize_dice(Dice *dice, int sides) {
    if (dice == NULL || sides < 1 || sides > MAX_SIDES) {
        fprintf(stderr, "Invalid dice configuration\n");
        exit(EXIT_FAILURE);
    }

    dice->sides = sides;
    for (int i = 0; i < MAX_ROLLS; i++) {
        dice->rolls[i] = 0;
    }
    dice->total = 0;
}

void roll_dice(Dice *dice) {
    if (dice == NULL) {
        fprintf(stderr, "Invalid dice object\n");
        exit(EXIT_FAILURE);
    }

    if (dice->rolls[MAX_ROLLS - 1] >= MAX_ROLLS) {
        fprintf(stderr, "Maximum number of rolls reached\n");
        return;
    }

    dice->rolls[dice->rolls[MAX_ROLLS - 1] + 1] = rand() % (dice->sides + 1);
    dice->total += dice->rolls[dice->rolls[MAX_ROLLS - 1]];
}

void print_dice_rolls(const Dice *dice) {
    if (dice == NULL) {
        fprintf(stderr, "Invalid dice object\n");
        exit(EXIT_FAILURE);
    }

    printf("Rolled %d %d-sided dice %d times:\n", dice->sides, dice->rolls[MAX_ROLLS - 1] + 1, dice->rolls[MAX_ROLLS - 1]);
    for (int i = 0; i <= dice->rolls[MAX_ROLLS - 1]; i++) {
        printf("%d ", dice->rolls[i]);
    }
    printf("\nTotal: %d\n", dice->total);
}

int main() {
    srand(time(NULL));

    Dice dice;
    initialize_dice(&dice, 6);

    int rolls;
    while (1) {
        printf("Enter the number of dice to roll and the number of rolls (0 to quit): ");
        if (scanf("%d%*c%d", &dice.sides, &rolls) != 3) {
            fprintf(stderr, "Invalid input. Use the format: <number of dice> <number of rolls>\n");
            continue;
        }

        if (rolls == 0) {
            break;
        }

        for (int i = 0; i < rolls; i++) {
            roll_dice(&dice);
        }

        print_dice_rolls(&dice);
        initialize_dice(&dice, 6);
    }

    return EXIT_SUCCESS;
}