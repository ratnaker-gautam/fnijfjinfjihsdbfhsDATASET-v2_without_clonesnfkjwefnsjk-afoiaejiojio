//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 100

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_DISKS) {
        printf("Invalid number of disks.\n");
        return 1;
    }

    int disks[MAX_DISKS];
    for (int i = n; i >= 1; i--) {
        disks[i] = i;
    }

    int start_rod = 1;
    int end_rod = 3;
    int aux_rod = 2;

    printf("Starting position:\n");
    print_disks(disks, n, start_rod);

    move_disks(n, start_rod, end_rod, aux_rod);

    printf("Ending position:\n");
    print_disks(disks, n, end_rod);

    return 0;
}

void move_disks(int n, int start_rod, int end_rod, int aux_rod) {
    if (n == 1) {
        printf("Move disk 1 from rod %d to rod %d.\n", start_rod, end_rod);
    } else {
        move_disks(n - 1, start_rod, aux_rod, end_rod);
        printf("Move disk %d from rod %d to rod %d.\n", n, start_rod, end_rod);
        move_disks(n - 1, aux_rod, end_rod, start_rod);
    }
}

void print_disks(int disks[], int n, int rod) {
    for (int i = n; i >= 1; i--) {
        if (disks[i] == rod) {
            printf("%d ", i);
        }
    }
    printf("\n");
}