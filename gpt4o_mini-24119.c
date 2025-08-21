//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define SIZE 4

void printBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", board[i][j]);
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void shuffleBoard(int board[SIZE][SIZE]) {
    int numbers[SIZE * SIZE / 2];
    for (int i = 0; i < SIZE * SIZE / 2; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle numbers
    for (int i = 0; i < SIZE * SIZE / 2; i++) {
        int randomIndex = rand() % (SIZE * SIZE / 2);
        int temp = numbers[i];
        numbers[i] = numbers[randomIndex];
        numbers[randomIndex] = temp;
    }

    // Fill the board with pairs
    int k = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j += 2) {
            board[i][j] = numbers[k];
            board[i][j + 1] = numbers[k];
            k++;
        }
    }

    // Shuffle the board
    for (int i = 0; i < SIZE * SIZE; i++) {
        int x1 = rand() % SIZE;
        int y1 = rand() % SIZE;
        int x2 = rand() % SIZE;
        int y2 = rand() % SIZE;

        int temp = board[x1][y1];
        board[x1][y1] = board[x2][y2];
        board[x2][y2] = temp;
    }
}

int isGameOver(int revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!revealed[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    
    int board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0}; // Initially, everything is hidden
    shuffleBoard(board);
    
    printf("Welcome to the Memory Game! (or as we like to call it, 'Who Wants To Mismatched?')\n");
    printf("You will reveal the numbers behind the doors! Can you find all pairs?\n");
    sleep(1);
    
    while (!isGameOver(revealed)) {
        printBoard(board, revealed);
        
        int x1, y1, x2, y2;
        printf("Select your first pair (row and column, e.g., 0 1 for (0,1)): ");
        scanf("%d %d", &x1, &y1);
        
        // Validate input
        if (x1 < 0 || x1 >= SIZE || y1 < 0 || y1 >= SIZE || revealed[x1][y1]) {
            printf("Invalid choice! That's like trying to find a unicorn in the kitchen!\n");
            continue;
        }
        
        revealed[x1][y1] = 1;
        printBoard(board, revealed);
        
        printf("Select your second pair: ");
        scanf("%d %d", &x2, &y2);
        
        if (x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE || revealed[x2][y2]) {
            printf("Revealing a non-existent number? That's a bold strategy!\n");
            revealed[x1][y1] = 0;
            continue;
        }
        
        revealed[x2][y2] = 1;

        printBoard(board, revealed);

        // Check if they match
        if (board[x1][y1] == board[x2][y2]) {
            printf("You've found a match, you memory wizard!\n");
        } else {
            printf("Oops! No match! Better luck next time, memory novice!\n");
            sleep(2); // Pause to let the player see the revealed numbers
            revealed[x1][y1] = 0;
            revealed[x2][y2] = 0;
        }
    }
    
    printf("Congratulations! You've revealed all pairs! You are now officially a memory master! Go out and impress everyone with your brain tricks!\n");
    
    return 0;
}