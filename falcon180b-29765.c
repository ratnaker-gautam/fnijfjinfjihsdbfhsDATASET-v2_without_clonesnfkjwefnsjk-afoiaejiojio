//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define DELAY 100000 // 100ms delay

void move(int n, char from_rod, char to_rod, char aux_rod) {
    printf("Move disk %d from rod %c to rod %c using rod %c as auxiliary\n", n, from_rod, to_rod, aux_rod);
    printf("Current state:\n");
    print_tower(n, from_rod, to_rod, aux_rod);
    printf("\n");
}

void print_tower(int n, char from_rod, char to_rod, char aux_rod) {
    printf("From rod %c:\n", from_rod);
    for (int i = n; i >= 1; i--) {
        printf("    Disk %d\n", i);
    }
    printf("\n");

    printf("To rod %c:\n", to_rod);
    for (int i = 1; i <= n; i++) {
        printf("    Disk %d\n", i);
    }
    printf("\n");

    printf("Auxiliary rod %c:\n", aux_rod);
    for (int i = 1; i <= n - 1; i++) {
        printf("    Disk %d\n", i);
    }
    printf("\n");
}

void hanoi(int n, char from_rod, char to_rod, char aux_rod) {
    if (n == 1) {
        move(1, from_rod, to_rod, aux_rod);
        return;
    }

    hanoi(n - 1, from_rod, aux_rod, to_rod);
    move(n, from_rod, to_rod, aux_rod);
    hanoi(n - 1, aux_rod, to_rod, from_rod);
}

int main() {
    srand(time(NULL));
    int n = rand() % MAX_DISKS + 1;
    printf("Solving Tower of Hanoi with %d disks...\n", n);

    char from_rod = 'A';
    char to_rod = 'C';
    char aux_rod = 'B';

    hanoi(n, from_rod, to_rod, aux_rod);

    return 0;
}