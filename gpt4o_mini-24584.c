//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Function to move disks from source to destination
void moveDisk(int n, char source, char destination) {
    printf("Move disk %d from %c to %c\n", n, source, destination);
}

// Recursive function to solve Tower of Hanoi
void towerOfHanoi(int n, char source, char auxiliary, char destination) {
    if (n == 1) {
        moveDisk(1, source, destination);
        return;
    }
    
    // Move n-1 disks from source to auxiliary
    towerOfHanoi(n - 1, source, destination, auxiliary);
    
    // Move the nth disk from source to destination
    moveDisk(n, source, destination);
    
    // Move the n-1 disks from auxiliary to destination
    towerOfHanoi(n - 1, auxiliary, source, destination);
}

// Function to calculate the total number of moves required
long long int calculateMoves(int n) {
    return (long long int)pow(2, n) - 1; // 2^n - 1
}

int main() {
    int n; // Number of disks

    // Prompt user for number of disks
    printf("Enter the number of disks (1-64): ");
    scanf("%d", &n);

    // Validate input (n must be greater than 0 and less than or equal to 64 to avoid overflow)
    if (n < 1 || n > 64) {
        printf("Invalid input. Please enter a number between 1 and 64.\n");
        return 1;
    }

    // Display the total number of moves needed to solve the puzzle
    long long int totalMoves = calculateMoves(n);
    printf("Total moves required to solve the Tower of Hanoi with %d disks: %lld\n", n, totalMoves);

    // Call the function to solve Tower of Hanoi
    printf("Steps involved in solving the Tower of Hanoi:\n");
    towerOfHanoi(n, 'A', 'B', 'C'); // A, B and C are the names of the rods

    return 0;
}