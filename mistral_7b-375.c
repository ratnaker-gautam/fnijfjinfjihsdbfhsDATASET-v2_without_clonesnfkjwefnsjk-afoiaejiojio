//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOWERS 3
#define DISKS 10

typedef struct {
    int num_disks;
    char name[20];
} tower;

void hanoi(int n, char from_rod, char to_rod, char aux_rod);
void print_towers(tower towers[TOWERS]);
void init_towers(tower towers[TOWERS]);

int main() {
    srand(time(NULL));

    tower towers[TOWERS];
    init_towers(towers);

    printf("Let's play an interesting version of Tower of Hanoi!\n");
    printf("Your challenge is to move %d disks from tower %s to tower %s using the auxiliary tower %s.\n", DISKS, "A", "C", "B");
    printf("The disks are numbered from %d to %d.\n", DISKS, DISKS + 1);

    int from_rod = 'A';
    int to_rod = 'C';
    int aux_rod = 'B';

    hanoi(DISKS, from_rod, to_rod, aux_rod);

    printf("\nThe towers look like this now:\n");
    print_towers(towers);

    return 0;
}

void hanoi(int n, char from_rod, char to_rod, char aux_rod) {
    if (n > 0) {
        int temp_rod;

        if (n % 2 == 0) {
            temp_rod = aux_rod;
            aux_rod = to_rod;
            to_rod = temp_rod;
        }

        printf("Move disk %d from tower %c to tower %c.\n", n, from_rod, to_rod);

        if (n > 1) {
            int half = n - 1;
            hanoi(half, from_rod, aux_rod, to_rod);
            hanoi(half, aux_rod, to_rod, from_rod);
        } else {
            hanoi(n - 1, aux_rod, to_rod, from_rod);
        }
    }
}

void print_towers(tower towers[TOWERS]) {
    for (int i = 0; i < TOWERS; i++) {
        printf("Tower %c: ", 'A' + i);
        for (int j = 0; j < towers[i].num_disks; j++) {
            printf("Disk %d ", j + 1);
        }
        printf("\n");
    }
}

void init_towers(tower towers[TOWERS]) {
    for (int i = 0; i < TOWERS; i++) {
        towers[i].num_disks = rand() % (DISKS / 2) + (DISKS % 2) / 2;
        strcpy(towers[i].name, "Tower ");
        strcat(towers[i].name, (char)('A' + i));
    }
}