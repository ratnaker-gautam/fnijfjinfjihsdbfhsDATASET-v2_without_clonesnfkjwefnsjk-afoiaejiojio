//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: active
#include <stdio.h>
#include <stdlib.h>

void moveDisk(int disk, char from, char to) {
    printf("Move disk %d from %c to %c\n", disk, from, to);
}

void towerOfHanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        moveDisk(1, from, to);
        return;
    }
    towerOfHanoi(n - 1, from, aux, to);
    moveDisk(n, from, to);
    towerOfHanoi(n - 1, aux, to, from);
}

void printTowers(int n, char towers[3][n+1], int top[3]) {
    printf("Current state of the towers:\n");
    for (int i = n; i > 0; i--) {
        for (int j = 0; j < 3; j++) {
            if (top[j] >= i) {
                printf("|%d| ", towers[j][top[j] - i]);
            } else {
                printf(" | ");
            }
        }
        printf("\n");
    }
    printf("A  B  C\n");
}

int main() {
    int numDisks;

    printf("Welcome to the Tower of Hanoi!\n");
    printf("Enter the number of disks (1 - 9): ");
    scanf("%d", &numDisks);

    if (numDisks < 1 || numDisks > 9) {
        printf("Please enter a valid number of disks between 1 and 9.\n");
        return 1;
    }

    char towers[3][numDisks + 1];
    int top[3] = { numDisks, 0, 0 };

    // Initialize the source tower
    for (int i = numDisks; i >= 1; i--) {
        towers[0][numDisks - i] = i;
    }

    printf("Initial configuration:\n");
    printTowers(numDisks, towers, top);
    
    // Start the recursive Tower of Hanoi solution
    towerOfHanoi(numDisks, 'A', 'C', 'B');
    
    printf("Finished moving all disks!\n");
    return 0;
}