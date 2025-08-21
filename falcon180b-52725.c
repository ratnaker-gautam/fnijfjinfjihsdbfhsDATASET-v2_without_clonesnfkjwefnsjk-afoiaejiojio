//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DICE 100
#define MAX_SIDES 1000

typedef struct {
    int num_sides;
    char *name;
} dice_t;

dice_t dice[MAX_DICE];

void init_dice() {
    int i;
    for (i = 0; i < MAX_DICE; i++) {
        dice[i].name = NULL;
    }
}

void add_dice(char *name, int num_sides) {
    int i;
    for (i = 0; i < MAX_DICE; i++) {
        if (dice[i].name == NULL) {
            dice[i].name = strdup(name);
            dice[i].num_sides = num_sides;
            return;
        }
    }
}

int roll_dice(char *name) {
    int i;
    for (i = 0; i < MAX_DICE; i++) {
        if (dice[i].name!= NULL && strcmp(dice[i].name, name) == 0) {
            return rand() % dice[i].num_sides + 1;
        }
    }
    return 0;
}

void print_dice() {
    int i;
    for (i = 0; i < MAX_DICE; i++) {
        if (dice[i].name!= NULL) {
            printf("%s (%d sides)\n", dice[i].name, dice[i].num_sides);
        }
    }
}

int main() {
    srand(time(NULL));
    init_dice();

    add_dice("d6", 6);
    add_dice("d20", 20);

    int num_rolls = 10;
    int *results = malloc(num_rolls * sizeof(int));

    int i;
    for (i = 0; i < num_rolls; i++) {
        char dice_name[32];
        sprintf(dice_name, "d%d", rand() % MAX_SIDES + 1);
        results[i] = roll_dice(dice_name);
    }

    printf("Rolling %d dice...\n", num_rolls);
    for (i = 0; i < num_rolls; i++) {
        printf("%d\n", results[i]);
    }

    free(results);
    return 0;
}