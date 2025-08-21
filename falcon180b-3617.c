//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of disks to be moved
#define MAX_DISKS 20

// Define the maximum number of moves allowed
#define MAX_MOVES 1000000

// Define the number of moves per second
#define MOVES_PER_SECOND 10

// Define the initial configuration of the towers
#define A_TOWER 1
#define B_TOWER 2
#define C_TOWER 3

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));
    
    // Initialize the towers
    int towers[3][MAX_DISKS];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < MAX_DISKS; j++) {
            towers[i][j] = 0;
        }
    }
    
    // Set the initial configuration of the towers
    towers[A_TOWER][0] = 1;
    towers[B_TOWER][0] = 0;
    towers[C_TOWER][0] = 0;
    
    // Print the initial configuration of the towers
    printf("Initial configuration:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < MAX_DISKS; j++) {
            printf("%d ", towers[i][j]);
        }
        printf("\n");
    }
    
    // Define the move function
    void move(int from, int to, int n) {
        // Check if the move is valid
        if (from < 0 || from >= 3 || to < 0 || to >= 3 || towers[from][n] == 0) {
            return;
        }
        
        // Move the disk
        towers[to][n] = towers[from][n];
        towers[from][n] = 0;
        
        // Print the move
        printf("Move disk %d from tower %d to tower %d\n", n, from, to);
    }
    
    // Define the recursive function to solve the problem
    void hanoi(int n, int from, int to, int aux) {
        // Base case
        if (n == 1) {
            move(from, to, 0);
            return;
        }
        
        // Recursive case
        hanoi(n - 1, from, aux, to);
        move(from, to, n);
        hanoi(n - 1, aux, to, from);
    }
    
    // Define the main loop of the program
    int moves = 0;
    while (moves < MAX_MOVES) {
        // Generate a random move
        int from = rand() % 3;
        int to = rand() % 3;
        int n = rand() % MAX_DISKS + 1;
        
        // Check if the move is valid
        if (towers[from][n] == 0) {
            continue;
        }
        
        // Move the disk
        hanoi(n, from, to, (from + to) % 3);
        
        // Print the current configuration of the towers
        printf("Current configuration:\n");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < MAX_DISKS; j++) {
                printf("%d ", towers[i][j]);
            }
            printf("\n");
        }
        
        // Check if the problem is solved
        if (towers[to][n] == 0) {
            printf("Problem solved in %d moves\n", moves);
            break;
        }
        
        // Increment the number of moves
        moves++;
        
        // Wait for some time to simulate the move
        usleep(MOVES_PER_SECOND * 1000000);
    }
    
    // Exit the program
    return 0;
}