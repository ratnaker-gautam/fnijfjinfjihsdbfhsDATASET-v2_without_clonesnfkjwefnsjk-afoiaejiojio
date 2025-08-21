//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 64

typedef struct Piece {
    int x, y;
    char color;
} Piece;

void movePiece(Piece *piece, int dx, int dy) {
    piece->x += dx;
    piece->y += dy;
}

int main() {
    Piece *board[BOARD_SIZE];
    int i, j, move, x, y;

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = NULL;
    }

    // Create the pieces
    for (i = 0; i < 12; i++) {
        board[i] = malloc(sizeof(Piece));
        board[i]->x = i;
        board[i]->y = 0;
        board[i]->color = 'b';
    }

    for (i = 0; i < 12; i++) {
        board[i + 12] = malloc(sizeof(Piece));
        board[i + 12]->x = i;
        board[i + 12]->y = 7;
        board[i + 12]->color = 'r';
    }

    // Game loop
    while (1) {
        printf("Enter move (x, y): ");
        scanf("%d %d", &x, &y);

        // Validate move
        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
            printf("Invalid move.\n");
            continue;
        }

        // Check if piece is moving to a valid position
        if (board[x] && board[x]->color != board[board[x]->x]->color) {
            printf("Invalid move.\n");
            continue;
        }

        // Move the piece
        movePiece(board[x], x - board[x]->x, y - board[x]->y);

        // Check if the piece has moved to the opposite side of the board
        if (board[x]->y == 0) {
            board[x]->color = 'r';
        } else if (board[x]->y == 7) {
            board[x]->color = 'b';
        }

        // Print the board
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                if (board[i] && board[i]->x == j) {
                    printf("%c ", board[i]->color);
                } else {
                    printf(" .");
                }
            }
            printf("\n");
        }

        // Check if the game is over
        if (board[0]->color == board[11]->color) {
            printf("Game over! %c won!\n", board[0]->color);
            break;
        }
    }

    return 0;
}