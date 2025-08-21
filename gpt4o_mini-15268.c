//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: retro
#include <stdio.h>

// Function to solve Tower of Hanoi
void hanoi(int n, char from_rod, char to_rod, char aux_rod) {
    if (n == 1) {
        printf("Move disk 1 from rod %c to rod %c\n", from_rod, to_rod);
        return;
    }
    hanoi(n - 1, from_rod, aux_rod, to_rod);
    printf("Move disk %d from rod %c to rod %c\n", n, from_rod, to_rod);
    hanoi(n - 1, aux_rod, to_rod, from_rod);
}

// Function to display the state of rods
void display_rods(int n, char rods[3][n]) {
    printf("\nCurrent State of Rods:\n");
    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j < 3; j++) {
            if (rods[j][i] == 0) {
                printf(" |  ");
            } else {
                printf(" %d | ", rods[j][i]);
            }
        }
        printf("\n");
    }
    printf("----A---B---C----\n");
    printf(" Rods    1   2   3\n\n");
}

int main() {
    int n; // Number of disks
    printf("########## TOWER OF HANOI ##########\n");
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    // Initialize rods
    char rods[3][n];
    for (int i = 0; i < n; i++) {
        rods[0][i] = i + 1; // Fill from rod A
        rods[1][i] = 0;     // Rod B is empty
        rods[2][i] = 0;     // Rod C is empty
    }

    display_rods(n, rods); // Display initial state

    printf("Instructions to move the disks:\n");
    hanoi(n, 'A', 'C', 'B');

    // Simulate the moves
    for(int i = 1; i <= n; i++) {
        // Move from A to C (based on the solution)
        rods[0][n-i] = 0;   // Remove disk from A
        rods[2][n-i] = i;   // Place on C
        display_rods(n, rods);
    }

    printf("All disks moved successfully from A to C!\n");
    printf("#####################################\n");
    
    return 0;
}