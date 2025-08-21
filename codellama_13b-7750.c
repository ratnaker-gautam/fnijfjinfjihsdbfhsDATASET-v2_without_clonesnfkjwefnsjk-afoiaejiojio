//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Cryptic
#include <stdio.h>

int main() {
    int n = 3; // Number of disks
    int t1 = 1, t2 = 2, t3 = 3; // Tower 1, 2, 3
    int d = 0; // Current disk being moved
    int steps = 0; // Number of steps

    // Print initial state
    printf("Initial state:\n");
    printf("Tower 1: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");
    printf("Tower 2: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");
    printf("Tower 3: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");

    // Solve the puzzle
    while (d < n) {
        // Move top disk from t1 to t3
        printf("Move disk %d from tower %d to tower %d\n", d + 1, t1, t3);
        steps++;
        d++;
        // Move top disk from t1 to t2
        printf("Move disk %d from tower %d to tower %d\n", d + 1, t1, t2);
        steps++;
        d++;
        // Move top disk from t2 to t3
        printf("Move disk %d from tower %d to tower %d\n", d + 1, t2, t3);
        steps++;
        d++;
    }

    // Print final state
    printf("Final state:\n");
    printf("Tower 1: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");
    printf("Tower 2: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");
    printf("Tower 3: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");

    // Print number of steps
    printf("Number of steps: %d\n", steps);

    return 0;
}