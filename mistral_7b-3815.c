//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DISKS 10

void hanoi(int base, int source, int target, int num_disks);
void print_status(int base, int source, int target, int num_disks);

int main() {
    int base, source, target;
    srand(time(NULL));

    base = rand() % 3 + 1;
    source = rand() % 3 + 1;
    target = rand() % 3 + 1;

    if (base == source || base == target || source == target) {
        printf("Error: base, source, or target cannot be the same!\n");
        return 1;
    }

    hanoi(base, source, target, NUM_DISKS);

    return 0;
}

void hanoi(int base, int source, int target, int num_disks) {
    if (num_disks > 0) {
        // Move the top N-1 disks from source to aux, so they are out of the way
        int aux = 6 - base - source;
        hanoi(base, aux, target, num_disks - 1);

        // Move the last disk from source to target
        print_status(base, source, target, num_disks);
        printf("Disk %d from %c to %c\n", num_disks, source + 'A' - 1, target + 'A' - 1);

        // Move the N-1 disks from aux to target
        hanoi(aux, target, base, num_disks - 1);
    }
}

void print_status(int base, int source, int target, int num_disks) {
    int i;
    printf("\nCurrent status:\n");
    printf("Base %c: ", base + 'A' - 1);
    for (i = 1; i <= num_disks; i++)
        printf(" Disk %d", i);
    printf("\n");

    printf("Source %c: ", source + 'A' - 1);
    for (i = 1; i <= num_disks; i++) {
        if (i != num_disks)
            printf("   Disk %d", i);
    }
    printf("\n");

    printf("Target %c: ", target + 'A' - 1);
    for (i = 1; i <= num_disks; i++) {
        if (i != 1)
            printf("   Disk %d", i);
    }
    printf(" Disk %d\n", num_disks);
}