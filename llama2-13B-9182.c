//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    srand(time(NULL));

    // Initialize the game board
    char board[WIDTH][HEIGHT] = {
        {' ',' ',' ',' ',' ',' ',' ',' ',' '},
        {'S',' ',' ',' ',' ',' ',' ',' ',' '},
        {' ','S',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' ',' '}
    };

    // Print the game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    // Game logic
    int turn = 1;
    int x = 0, y = 0;
    char move = 'U'; // Up, Down, Left, or Right

    while (1) {
        printf("It's your turn, what's your move? (U/D/L/R) ");
        scanf("%c", &move);

        // Check if the move is valid
        if (move == 'U' && y > 0) {
            board[x][y-1] = 'S';
            board[x][y] = ' ';
        } else if (move == 'D' && y < HEIGHT-1) {
            board[x][y+1] = 'S';
            board[x][y] = ' ';
        } else if (move == 'L' && x > 0) {
            board[x-1][y] = 'S';
            board[x][y] = ' ';
        } else if (move == 'R' && x < WIDTH-1) {
            board[x+1][y] = 'S';
            board[x][y] = ' ';
        } else {
            printf("Invalid move, try again!\n");
            continue;
        }

        // Update the game board
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Check if the game is over
        if (board[0][0] == 'S' && board[WIDTH-1][HEIGHT-1] == 'S') {
            printf("Congratulations, you won! \n");
            break;
        }
    }

    return 0;
}