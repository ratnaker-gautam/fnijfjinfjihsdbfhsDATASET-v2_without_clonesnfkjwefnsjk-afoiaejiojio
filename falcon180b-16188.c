//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 20

int main() {
    int num_disks;
    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    if (num_disks < 1 || num_disks > MAX_DISKS) {
        printf("Invalid number of disks.\n");
        return 1;
    }

    int disks[MAX_DISKS];
    for (int i = 0; i < num_disks; i++) {
        disks[i] = i + 1;
    }

    printf("Initial configuration:\n");
    for (int i = 0; i < num_disks; i++) {
        printf("%d ", disks[i]);
    }
    printf("\n");

    srand(time(NULL));
    int from_peg = rand() % 3;
    int to_peg = rand() % 3;

    while (from_peg == to_peg) {
        to_peg = rand() % 3;
    }

    int aux_peg = (from_peg + 2) % 3;

    printf("Move %d disks from peg %d to peg %d, using peg %d as auxiliary.\n",
           num_disks, from_peg + 1, to_peg + 1, aux_peg + 1);

    move_disks(disks, num_disks, from_peg, to_peg, aux_peg);

    printf("Final configuration:\n");
    for (int i = 0; i < num_disks; i++) {
        printf("%d ", disks[i]);
    }
    printf("\n");

    return 0;
}

void move_disks(int disks[], int num_disks, int from_peg, int to_peg, int aux_peg) {
    if (num_disks == 1) {
        disks[0] = to_peg + 1;
        printf("%d -> %d\n", from_peg + 1, to_peg + 1);
        return;
    }

    move_disks(disks, num_disks - 1, from_peg, aux_peg, to_peg);

    disks[num_disks - 1] = to_peg + 1;
    printf("%d -> %d\n", from_peg + 1, to_peg + 1);

    move_disks(disks, num_disks - 1, aux_peg, to_peg, from_peg);
}