//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10

void print_disks(int disks[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", disks[i]);
    }
    printf("\n");
}

void move_disk(int disks[], int n, int from, int to) {
    if (n == 1) {
        printf("Move disk 1 from %d to %d\n", from, to);
        disks[to] = disks[from];
        return;
    }

    int aux = (from == 1)? 3 : 1;
    move_disk(disks, n - 1, from, aux);
    move_disk(disks, n - 1, aux, to);
    move_disk(disks, n - 1, 1, from);
}

void hanoi(int disks, int from, int to, int aux) {
    if (disks == 1) {
        printf("Move disk 1 from %d to %d\n", from, to);
        return;
    }

    hanoi(disks - 1, from, aux, to);
    printf("Move disk %d from %d to %d\n", disks, from, to);
    hanoi(disks - 1, aux, to, from);
}

void solve_tower_of_hanoi(int n) {
    int disks[MAX_DISKS];
    for (int i = n; i >= 1; i--) {
        disks[n - i] = i;
    }

    hanoi(n, 1, 3, 2);
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Solving Tower of Hanoi problem with %d disks\n", n);
    solve_tower_of_hanoi(n);
    return 0;
}