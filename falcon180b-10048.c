//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 1000
#define MAX_DICE 100
#define MAX_ROLLS 1000

typedef struct {
    int num_sides;
    int value;
} die_t;

typedef struct {
    int num_dice;
    die_t dice[MAX_DICE];
} roll_t;

void init_die(die_t *die) {
    die->num_sides = 6;
    die->value = 0;
}

void init_roll(roll_t *roll) {
    roll->num_dice = 0;
}

void add_die(roll_t *roll) {
    if (roll->num_dice >= MAX_DICE) {
        printf("Error: Maximum number of dice reached.\n");
        return;
    }

    init_die(&roll->dice[roll->num_dice]);
    roll->num_dice++;
}

void roll_dice(roll_t *roll, int num_rolls) {
    srand(time(0));

    for (int i = 0; i < num_rolls; i++) {
        for (int j = 0; j < roll->num_dice; j++) {
            roll->dice[j].value = rand() % roll->dice[j].num_sides + 1;
        }

        printf("Roll %d: ", i+1);
        for (int j = 0; j < roll->num_dice; j++) {
            printf("%d ", roll->dice[j].value);
        }
        printf("\n");
    }
}

int main() {
    roll_t roll;
    init_roll(&roll);

    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Add a die\n");
        printf("2. Roll the dice\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_die(&roll);
                break;
            case 2:
                int num_rolls;
                do {
                    printf("Enter number of rolls: ");
                    scanf("%d", &num_rolls);
                } while (num_rolls <= 0 || num_rolls > MAX_ROLLS);

                roll_dice(&roll, num_rolls);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}