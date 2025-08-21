//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 1000
#define MAX_SIDES 1000
#define MAX_ROLLS 1000

typedef struct {
    int sides;
    int rolls;
    int results[MAX_ROLLS];
} dice_t;

void roll_dice(dice_t *dice) {
    for (int i = 0; i < dice->rolls; i++) {
        dice->results[i] = rand() % dice->sides + 1;
    }
}

void print_dice_results(dice_t *dice) {
    printf("Dice (%d sides) results:\n", dice->sides);
    for (int i = 0; i < dice->rolls; i++) {
        printf("%d ", dice->results[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int num_dice;
    printf("How many dice do you want to roll? ");
    scanf("%d", &num_dice);

    dice_t dice[num_dice];

    for (int i = 0; i < num_dice; i++) {
        printf("Enter the number of sides for dice %d: ", i+1);
        scanf("%d", &dice[i].sides);

        printf("Enter the number of rolls for dice %d: ", i+1);
        scanf("%d", &dice[i].rolls);

        roll_dice(&dice[i]);
        print_dice_results(&dice[i]);
    }

    return 0;
}