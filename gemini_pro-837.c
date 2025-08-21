//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define PLAYER1 'W'
#define PLAYER2 'B'
#define EMPTY ' '

typedef struct {
    char piece;
    int x;
    int y;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = EMPTY;
            board[i][j].x = i;
            board[i][j].y = j;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                board[i][j].piece = PLAYER2;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                board[i][j].piece = PLAYER1;
            }
        }
    }
}

void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].piece);
        }
        printf("\n");
    }
}

int get_valid_moves(Piece piece, Piece *moves) {
    int num_moves = 0;

    if (piece.piece == PLAYER1) {
        if (piece.x > 1 && piece.y > 1 && board[piece.x - 1][piece.y - 1].piece == PLAYER2) {
            moves[num_moves].piece = PLAYER1;
            moves[num_moves].x = piece.x - 2;
            moves[num_moves].y = piece.y - 2;
            num_moves++;
        }

        if (piece.x > 1 && piece.y < BOARD_SIZE - 2 && board[piece.x - 1][piece.y + 1].piece == PLAYER2) {
            moves[num_moves].piece = PLAYER1;
            moves[num_moves].x = piece.x - 2;
            moves[num_moves].y = piece.y + 2;
            num_moves++;
        }
    } else if (piece.piece == PLAYER2) {
        if (piece.x < BOARD_SIZE - 2 && piece.y > 1 && board[piece.x + 1][piece.y - 1].piece == PLAYER1) {
            moves[num_moves].piece = PLAYER2;
            moves[num_moves].x = piece.x + 2;
            moves[num_moves].y = piece.y - 2;
            num_moves++;
        }

        if (piece.x < BOARD_SIZE - 2 && piece.y < BOARD_SIZE - 2 && board[piece.x + 1][piece.y + 1].piece == PLAYER1) {
            moves[num_moves].piece = PLAYER2;
            moves[num_moves].x = piece.x + 2;
            moves[num_moves].y = piece.y + 2;
            num_moves++;
        }
    }

    return num_moves;
}

int main() {
    init_board();
    print_board();

    while (1) {
        // Get the player's move
        int x1, y1, x2, y2;
        printf("Enter your move (e.g. 1 2 3 4): ");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        // Check if the move is valid
        Piece piece = board[x1 - 1][y1 - 1];
        Piece moves[4];
        int num_moves = get_valid_moves(piece, moves);

        int valid_move = 0;
        for (int i = 0; i < num_moves; i++) {
            if (moves[i].x == x2 - 1 && moves[i].y == y2 - 1) {
                valid_move = 1;
                break;
            }
        }

        if (!valid_move) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        board[x2 - 1][y2 - 1] = piece;
        board[x1 - 1][y1 - 1].piece = EMPTY;

        // Check if the game is over
        int player1_pieces = 0;
        int player2_pieces = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j].piece == PLAYER1) {
                    player1_pieces++;
                } else if (board[i][j].piece == PLAYER2) {
                    player2_pieces++;
                }
            }
        }

        if (player1_pieces == 0) {
            printf("Player 2 wins!\n");
            break;
        } else if (player2_pieces == 0) {
            printf("Player 1 wins!\n");
            break;
        }

        // Print the board
        print_board();
    }

    return 0;
}