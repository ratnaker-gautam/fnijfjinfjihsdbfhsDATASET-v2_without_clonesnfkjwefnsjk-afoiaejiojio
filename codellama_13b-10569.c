//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: unmistakable
// Tower of Hanoi Problem
// Unique C Program in an Unmistakable Style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

int main() {
    int numDisks = 3;
    int fromPeg = 1;
    int toPeg = 2;
    int auxPeg = 3;
    int moves = 0;
    bool gameOver = false;

    srand(time(NULL));

    // Print the initial state of the game
    printf("Initial state:\n");
    for (int i = numDisks; i >= 1; i--) {
        printf("Disk %d: fromPeg %d, toPeg %d, auxPeg %d\n", i, fromPeg, toPeg, auxPeg);
    }

    // Play the game
    while (!gameOver) {
        // Generate a random move
        int move = rand() % 3;

        // Check if the move is valid
        if (move == 0 && fromPeg != auxPeg) {
            // Move disk from fromPeg to toPeg
            moves++;
            printf("Moving disk %d from peg %d to peg %d\n", numDisks, fromPeg, toPeg);
        } else if (move == 1 && auxPeg != toPeg) {
            // Move disk from auxPeg to toPeg
            moves++;
            printf("Moving disk %d from peg %d to peg %d\n", numDisks, auxPeg, toPeg);
        } else if (move == 2 && fromPeg != toPeg) {
            // Move disk from fromPeg to auxPeg
            moves++;
            printf("Moving disk %d from peg %d to peg %d\n", numDisks, fromPeg, auxPeg);
        } else {
            // Invalid move
            continue;
        }

        // Check if the game is over
        if (numDisks == 1) {
            gameOver = true;
            printf("Game over! Moves: %d\n", moves);
        }
    }

    return 0;
}