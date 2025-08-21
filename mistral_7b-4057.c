//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRATITUDE_LINES 10

void print_gratitude() {
    printf("I'm grateful for:\n");
    for (int i = 0; i < GRATITUDE_LINES; ++i) {
        int random_number = rand() % 10 + 1;
        switch (random_number) {
            case 1:
                printf("- beautiful sunsets\n");
                break;
            case 2:
                printf("- the sound of laughter\n");
                break;
            case 3:
                printf("- a good book\n");
                break;
            case 4:
                printf("- a warm cup of tea\n");
                break;
            case 5:
                printf("- a cozy blanket\n");
                break;
            case 6:
                printf("- a good night's sleep\n");
                break;
            case 7:
                printf("- a loving family\n");
                break;
            case 8:
                printf("- a good friend\n");
                break;
            case 9:
                printf("- a peaceful moment\n");
                break;
            case 10:
                printf("- a new opportunity\n");
                break;
            default:
                printf("- the unexpected\n");
                break;
        }
    }
}

int roll_dice(int sides) {
    return rand() % sides + 1;
}

int main() {
    srand(time(NULL));

    int num_rolls = 5;
    int dice_sides = 6;

    printf("Rolling the dice %d times, each die having %d sides:\n", num_rolls, dice_sides);

    for (int i = 0; i < num_rolls; ++i) {
        int roll = roll_dice(dice_sides);
        printf("Rolled a %d\n", roll);
    }

    print_gratitude();

    return 0;
}