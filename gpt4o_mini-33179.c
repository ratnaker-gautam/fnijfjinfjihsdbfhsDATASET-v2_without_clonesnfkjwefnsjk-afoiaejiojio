//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY '.'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void init_board(ChessBoard *cb) {
    char *initial[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(cb->board[i], initial[i]);
    }
}

void print_board(const ChessBoard *cb) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            putchar(cb->board[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
    printf("\n");
}

int is_valid_move(int start_x, int start_y, int end_x, int end_y, const ChessBoard *cb) {
    // Only simple rule example for pawn (P/p) movement
    char piece = cb->board[start_x][start_y];
    if (piece == EMPTY) {
        return 0;
    }

    if (piece == 'P') {
        return (start_x - end_x == 1 && start_y == end_y && cb->board[end_x][end_y] == EMPTY) || 
               (start_x - end_x == 1 && abs(start_y - end_y) == 1 && cb->board[end_x][end_y] >= 'a' && cb->board[end_x][end_y] <= 'z');
    } else if (piece == 'p') {
        return (end_x - start_x == 1 && start_y == end_y && cb->board[end_x][end_y] == EMPTY) || 
               (end_x - start_x == 1 && abs(start_y - end_y) == 1 && cb->board[end_x][end_y] >= 'A' && cb->board[end_x][end_y] <= 'Z');
    }

    // Add logic for other pieces...

    return 0;
}

void move_piece(ChessBoard *cb, int start_x, int start_y, int end_x, int end_y) {
    if (!is_valid_move(start_x, start_y, end_x, end_y, cb)) {
        printf("Invalid move!\n");
        return;
    }

    cb->board[end_x][end_y] = cb->board[start_x][start_y];
    cb->board[start_x][start_y] = EMPTY;
}

int main() {
    ChessBoard cb;
    init_board(&cb);
    print_board(&cb);

    char input[100];

    while (1) {
        int start_x, start_y, end_x, end_y;
        printf("Enter your move (format: x1 y1 x2 y2) or 'exit' to quit: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error. Exiting.\n");
            break;
        }

        if (sscanf(input, "%d %d %d %d", &start_x, &start_y, &end_x, &end_y) == 4) {
            move_piece(&cb, start_x, start_y, end_x, end_y);
            print_board(&cb);
        } else if (strcmp(input, "exit\n") == 0) {
            break;
        } else {
            printf("Invalid input format!\n");
        }
    }

    return 0;
}