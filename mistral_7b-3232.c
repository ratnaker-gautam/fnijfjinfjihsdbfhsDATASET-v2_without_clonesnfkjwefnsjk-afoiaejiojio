//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DISK_SIZE 10
#define MIN(x, y) ((x) < (y) ? (x) : (y))
void hanoi(int source, int target, int aux, int numDisks) {
    if (numDisks > 0) {
        hanoi(source, aux, target, numDisks - 1); // Move top n-1 disks from source to aux
        printf("Monkey moves disk %d from tower %d to tower %d.\n", numDisks, source, target);
        hanoi(aux, target, source, numDisks - 1); // Move n-1 disks from aux to target
    }
}
int main() {
    int source, target, aux;
    char towers[3][DISK_SIZE + 1];
    int numDisks;

    strcpy(towers[0], "Tower of Monkeys");
    strcpy(towers[1], "Tower of Wisdom");
    strcpy(towers[2], "Tower of Fools");

    printf("Welcome to the Hanoi Tower Challenge!\n");
    printf("There are %d disks on the Tower of Monkeys. Let's help Monkey move them all to the Tower of Wisdom.\n", DISK_SIZE);
    printf("Here are the towers:\n");
    printTowers(towers);

    source = 0;
    target = 2;
    aux = 1;
    numDisks = DISK_SIZE;

    hanoi(source, target, aux, numDisks);

    printf("Congratulations, Monkey! You have moved all %d disks to the Tower of Wisdom.\n", numDisks);
    printf("Let's check the final arrangement:\n");
    printTowers(towers);

    return 0;
}

void printTowers(char towers[][DISK_SIZE + 1]) {
    int i, j, k;

    for (i = 0; i < 3; i++) {
        printf("%s: ", towers[i]);
        for (j = 0; j < DISK_SIZE; j++) {
            if (j > 0 && towers[i][j] != ' ') {
                printf(" %c ", towers[i][j] + 'A' - 'A');
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}