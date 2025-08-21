//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to generate Fibonacci sequence
int fibonacci(int n) {
    int t1 = 0, t2 = 1, nextTerm;
    for (int i = 0; i < n; ++i) {
        printf("%d ", t1);
        nextTerm = t1 + t2;
        t1 = t2;
        t2 = nextTerm;
    }
    return 0;
}

int main() {
    int n, choice;

    printf("Enter the number of terms to generate: ");
    scanf("%d", &n);

    system("clear");

    printf("\nSelect a visualization option:\n");
    printf("1. Spiral\n");
    printf("2. Tree\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            // Spiral visualization
            int x = 0, y = 0;
            for (int i = 0; i < n; ++i) {
                printf("%d ", fibonacci(i));
                if (i % 2 == 0) {
                    x++;
                } else {
                    y++;
                }
            }
            break;
        case 2:
            // Tree visualization
            for (int i = 0; i < n; ++i) {
                printf("%d ", fibonacci(i));
            }
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}