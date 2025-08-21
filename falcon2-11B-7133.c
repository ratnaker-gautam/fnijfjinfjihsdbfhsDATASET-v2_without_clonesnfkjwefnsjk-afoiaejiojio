//Falcon2-11B DATASET v1.0 Category: Dice Roller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Dice {
    int value1;
    int value2;
};

void rollDice(struct Dice *dice) {
    srand(time(0));
    int roll1 = rand() % 6 + 1;
    int roll2 = rand() % 6 + 1;
    dice->value1 = roll1;
    dice->value2 = roll2;
}

int main() {
    struct Dice dice1, dice2;
    rollDice(&dice1);
    rollDice(&dice2);

    if (dice1.value1 == dice2.value1) {
        if (dice1.value2 == dice2.value2) {
            printf("Double double!\n");
        } else {
            printf("Double!\n");
        }
    } else {
        printf("%d %d\n", dice1.value1, dice2.value2);
    }

    switch (dice1.value1 + dice2.value1) {
        case 1:
            printf("Congratulations!\n");
            break;
        case 2:
            printf("May the luck of the Irish be with you!\n");
            break;
        case 3:
            printf("The number 3 is your lucky charm!\n");
            break;
        case 4:
            printf("Four is an unlucky number!\n");
            break;
        case 5:
            printf("Five is an unlucky number!\n");
            break;
        case 6:
            printf("Six is an unlucky number!\n");
            break;
    }

    return 0;
}