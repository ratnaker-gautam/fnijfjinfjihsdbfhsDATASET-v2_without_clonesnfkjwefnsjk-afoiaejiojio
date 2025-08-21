//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    int *stackA = malloc(n * sizeof(int));
    int *stackB = malloc(n * sizeof(int));
    int *stackC = malloc(n * sizeof(int));

    printf("Initializing stacks...\n");
    for (int i = n - 1; i >= 0; i--) {
        stackA[i] = i + 1;
    }

    printf("Initializing stacks...\n");
    for (int i = n - 1; i >= 0; i--) {
        stackB[i] = 0;
    }

    printf("Initializing stacks...\n");
    for (int i = n - 1; i >= 0; i--) {
        stackC[i] = 0;
    }

    printf("Moves to be made: %d\n", n - 1);

    printf("Moving disks from stack A to stack C...\n");
    moveDisks(n, stackA, stackC, stackB);

    printf("Disks have been moved to stack C.\n");

    free(stackA);
    free(stackB);
    free(stackC);

    return 0;
}

void moveDisks(int n, int *stackA, int *stackB, int *stackC) {
    if (n == 1) {
        printf("Moving disk 1 from stack A to stack C...\n");
        stackA[0] = 0;
        stackC[0] = 1;
        return;
    }

    moveDisks(n - 1, stackA, stackC, stackB);

    printf("Moving disk %d from stack A to stack C...\n", n);
    stackA[n - 1] = 0;
    stackC[n - 1] = 1;
}