//Falcon-180B DATASET v1.0 Category: Table Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Function to generate a random number between 0 and MAX_NUM
int rand_num() {
    return rand() % MAX_NUM;
}

// Function to print the game board
void print_board(int board[MAX_NUM]) {
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", board[i]);
    }
    printf("\n");
}

// Function to check if the player has won
int check_win(int board[MAX_NUM]) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (board[i]!= i) {
            return 0;
        }
    }
    return 1;
}

// Function to swap two elements in an array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int board[MAX_NUM];
    int num_moves = 0;

    // Initialize the game board with numbers from 1 to MAX_NUM
    for (int i = 0; i < MAX_NUM; i++) {
        board[i] = i + 1;
    }

    // Shuffle the game board
    srand(time(NULL));
    for (int i = 0; i < MAX_NUM; i++) {
        int j = rand_num();
        swap(&board[i], &board[j]);
    }

    // Print the initial game board
    printf("Initial game board:\n");
    print_board(board);

    // Play the game
    while (1) {
        printf("Enter a number to move: ");
        int move = rand_num();
        int empty_spot = rand_num();

        while (board[empty_spot]!= 0) {
            empty_spot = rand_num();
        }

        swap(&board[move], &board[empty_spot]);
        num_moves++;

        // Check if the player has won
        if (check_win(board)) {
            printf("Congratulations! You win in %d moves.\n", num_moves);
            break;
        }

        // Print the updated game board
        printf("Game board after move %d:\n", num_moves);
        print_board(board);
    }

    return 0;
}