//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: introspective
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '},
{' ', ' ', ' '},
{' ', ' ', ' '}};

int available(int x, int y) {
    return board[x][y] == ' ';
}

void place_mark(int x, int y, char mark) {
    board[x][y] = mark;
}

int win(char mark) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[j][0] == mark && board[j][1] == mark && board[j][2] == mark) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
        return 1;
    }

    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) {
        return 1;
    }

    return 0;
}

int main() {
    char current_mark = 'X';
    char opponent_mark = 'O';

    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    while (!win(current_mark) && !win(opponent_mark) && available(rand() % BOARD_SIZE, rand() % BOARD_SIZE)) {
        place_mark(rand() % BOARD_SIZE, rand() % BOARD_SIZE, current_mark);
        current_mark = opponent_mark;
        opponent_mark = 'X' ^ 'O';
    }

    // Game over
    if (win(current_mark)) {
        printf("You win!");
    } else if (win(opponent_mark)) {
        printf("Opponent wins!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}