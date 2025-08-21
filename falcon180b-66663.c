//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10

void draw_tower(int n, char tower_from, char tower_to, char tower_aux) {
    int i;

    for (i = 0; i < n; i++) {
        if (i == 0) {
            printf("Move disk 1 from %c to %c\n", tower_from, tower_to);
        } else if (i == n - 1) {
            printf("Move disk %d from %c to %c\n", n, tower_from, tower_to);
        } else {
            printf("Move disk %d from %c to %c\n", i + 1, tower_from, tower_to);
        }

        printf("Current state of towers:\n");
        printf(" %c: ", tower_from);
        for (int j = 0; j < i; j++) {
            printf("-");
        }
        printf(" %d ", i + 1);
        for (int j = i + 1; j < n; j++) {
            printf("-");
        }
        printf("\n");
    }
}

void hanoi(int n, char tower_from, char tower_to, char tower_aux) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", tower_from, tower_to);
        return;
    }

    hanoi(n - 1, tower_from, tower_aux, tower_to);
    printf("Move disk %d from %c to %c\n", n, tower_from, tower_to);
    hanoi(n - 1, tower_aux, tower_to, tower_from);
}

int main(void) {
    int n;
    char tower_from, tower_to, tower_aux;

    srand(time(NULL));
    n = rand() % MAX_DISKS + 1;

    printf("Solving Tower of Hanoi with %d disks...\n", n);

    draw_tower(n, 'A', 'C', 'B');
    hanoi(n, 'A', 'C', 'B');

    return 0;
}