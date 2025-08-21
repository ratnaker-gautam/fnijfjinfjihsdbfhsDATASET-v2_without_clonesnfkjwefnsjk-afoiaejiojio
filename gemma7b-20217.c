//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: artistic
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Cell {
    int x, y;
    char state;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE] = {{
    {0, 0, ' '},
    {1, 0, ' '},
    {2, 0, ' '},
    {0, 1, ' '},
    {1, 1, ' '},
    {2, 1, ' '},
    {0, 2, ' '},
    {1, 2, ' '},
    {2, 2, ' '}
}};

char winner(void) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (cells[0][i].state == cells[1][i].state && cells[0][i].state == cells[2][i].state && cells[0][i].state != ' ') {
            return cells[0][i].state;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (cells[j][0].state == cells[j][1].state && cells[j][0].state == cells[j][2].state && cells[j][0].state != ' ') {
            return cells[j][0].state;
        }
    }

    // Check diagonals
    if (cells[0][0].state == cells[1][1].state && cells[0][0].state == cells[2][2].state && cells[0][0].state != ' ') {
        return cells[0][0].state;
    }

    // No winner
    return ' ';
}

int main() {
    srand(time(NULL));

    // Play until there is a winner or a draw
    while (winner() == ' ') {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make it
        if (cells[move_x][move_y].state == ' ') {
            cells[move_x][move_y].state = 'X';
        }
    }

    // Print the winner or draw
    switch (winner()) {
        case 'X':
            printf("Player 1 won!");
            break;
        case 'O':
            printf("Player 2 won!");
            break;
        default:
            printf("Draw!");
            break;
    }

    return 0;
}