//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SILENCE_THE_DEAD_FROG 0
#define DIE_WITH_PRIDE 1
#define DIE_WITH_SHAME 2
#define DIE_WITH_REGRET 3
#define DIE_WITH_JOY 4
#define DIE_WITH_HOPE 5
#define NUM_DICE 6

int main(void) {
    srand(time(NULL));

    char frog = SILENCE_THE_DEAD_FROG;
    int dice[NUM_DICE];

    for (int i = 0; i < NUM_DICE; i++) {
        dice[i] = 1 + rand() % 6;

        switch (dice[i]) {
            case 1:
                frog = DIE_WITH_SHAME;
                break;
            case 2:
                frog = DIE_WITH_REGRET;
                break;
            case 3:
                frog = DIE_WITH_HOPE;
                break;
            case 4:
                frog = DIE_WITH_JOY;
                break;
            case 5:
                frog = DIE_WITH_PRIDE;
                break;
            case 6:
                frog = SILENCE_THE_DEAD_FROG;
                break;
        }
    }

    for (int i = 0; i < NUM_DICE; i++) {
        printf("Die %d rolled a %d\n", i + 1, dice[i]);
    }

    printf("The frog %s.\n", frog == SILENCE_THE_DEAD_FROG ? "lives on" : "died with");

    switch (frog) {
        case DIE_WITH_SHAME:
            printf(" %s\n", "a sense of");
            break;
        case DIE_WITH_REGRET:
            printf(" %s\n", "a touch of");
            break;
        case DIE_WITH_HOPE:
            printf(" %s\n", "a glimmer of");
            break;
        case DIE_WITH_JOY:
            printf(" %s\n", "a burst of");
            break;
        case DIE_WITH_PRIDE:
            printf(" %s\n", "a sense of");
            break;
    }

    printf(" and %s.\n", frog == SILENCE_THE_DEAD_FROG ? "continues" : "left us");

    return EXIT_SUCCESS;
}