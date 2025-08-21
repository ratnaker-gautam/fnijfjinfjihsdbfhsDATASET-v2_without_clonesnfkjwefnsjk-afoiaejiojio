//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define DISK_COUNT 10
#define TOWER_A 1
#define TOWER_B 2
#define TOWER_C 3

typedef struct Disk {
    int number;
    int tower;
} Disk;

Disk tower_a[DISK_COUNT];
Disk tower_b[DISK_COUNT];
Disk tower_c[DISK_COUNT];

void print_towers() {
    printf("\nCurrent state of the towers:\n");
    printf("Tower A: ");
    for (int i = 0; i < DISK_COUNT; i++) {
        if (tower_a[i].number > 0)
            printf("Disk %d ", tower_a[i].number);
    }
    printf("\nTower B: ");
    for (int i = 0; i < DISK_COUNT; i++) {
        if (tower_b[i].number > 0)
            printf("Disk %d ", tower_b[i].number);
    }
    printf("\nTower C: ");
    for (int i = 0; i < DISK_COUNT; i++) {
        if (tower_c[i].number > 0)
            printf("Disk %d ", tower_c[i].number);
    }
    printf("\n");
}

void hanoi(int n, int from, int to, int aux) {
    if (n > 0) {
        hanoi(n - 1, from, aux, to);
        tower_c[DISK_COUNT - n].number = tower_a[from - 1].number;
        tower_c[DISK_COUNT - n].tower = TOWER_C;
        tower_a[from - 1].number = 0;
        tower_a[from - 1].tower = 0;
        print_towers();
        usleep(100000); // Sleep for a while to make the output readable

        hanoi(n - 1, aux, to, from);
    }
}

int main() {
    int i;

    for (i = 0; i < DISK_COUNT; i++) {
        tower_a[i].number = i + 1;
        tower_a[i].tower = TOWER_A;
        tower_b[i].number = 0;
        tower_b[i].tower = 0;
        tower_c[i].number = 0;
        tower_c[i].tower = 0;
    }

    hanoi(DISK_COUNT, TOWER_A, TOWER_C, TOWER_B);

    return 0;
}