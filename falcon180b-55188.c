//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10

void print_tower(int tower[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", tower[i]);
    }
    printf("\n");
}

void move_disk(int tower[], int n, int from, int to) {
    if (n == 1) {
        printf("Move disk 1 from rod %d to rod %d\n", from, to);
        return;
    }
    printf("Move disk %d from rod %d to rod %d\n", n, from, to);
    int i;
    for (i = 0; i < n - 1; i++) {
        printf("Move disk %d from rod %d to rod %d\n", n - i - 1, from, to == 2? 1 : 3);
    }
    tower[from] = 0;
    tower[to] = n;
}

void tower_of_hanoi(int n, int from_rod, int to_rod, int aux_rod) {
    int tower[MAX_DISKS];
    for (int i = n; i >= 1; i--) {
        tower[i - 1] = i;
        printf("Disk %d placed on rod %d\n", i, from_rod);
    }
    printf("Initial Tower:\n");
    print_tower(tower, n);
    move_disk(tower, n, from_rod, to_rod);
    printf("Final Tower:\n");
    print_tower(tower, n);
}

int main() {
    srand(time(NULL));
    int n = rand() % (MAX_DISKS - 1) + 1;
    int from_rod = rand() % 3;
    int to_rod = rand() % 3;
    while (from_rod == to_rod) {
        to_rod = rand() % 3;
    }
    int aux_rod = (from_rod + to_rod) % 3;
    printf("Number of disks: %d\n", n);
    printf("Initial tower:\n");
    tower_of_hanoi(n, from_rod, to_rod, aux_rod);
    return 0;
}