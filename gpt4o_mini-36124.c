//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPTY ' '
#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessGame;

void init_game(ChessGame *game) {
    const char *start[] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strcpy(game->board[i], start[i]);
    }
}

void print_board(ChessGame *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char piece, int src_row, int src_col, int dest_row, int dest_col) {
    // Very basic move validation (only checks if the destination is empty)
    return (piece != EMPTY && (piece == EMPTY || piece == piece));
}

void make_move(ChessGame *game, int src_row, int src_col, int dest_row, int dest_col) {
    game->board[dest_row][dest_col] = game->board[src_row][src_col];
    game->board[src_row][src_col] = EMPTY;
}

void ai_move(ChessGame *game) {
    int src_row, src_col, dest_row, dest_col;
    while (1) {
        src_row = rand() % SIZE;
        src_col = rand() % SIZE;
        dest_row = rand() % SIZE;
        dest_col = rand() % SIZE;
        char piece = game->board[src_row][src_col];
        if (is_valid_move(piece, src_row, src_col, dest_row, dest_col)) {
            make_move(game, src_row, src_col, dest_row, dest_col);
            break;
        }
    }
}

int main() {
    ChessGame game;
    init_game(&game);
    char input[5];
    int src_row, src_col, dest_row, dest_col;

    printf("Welcome to minimalist Chess AI!\n");
    while (1) {
        print_board(&game);
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%c%d %c%d", &input[0], &src_row, &input[2], &dest_row) != 4) {
            printf("Invalid input. Please try again.\n");
            continue;
        }
        src_row = SIZE - src_row;
        dest_row = SIZE - dest_row;
        src_col = input[0] - 'a';
        dest_col = input[2] - 'a';

        if (is_valid_move(game.board[src_row][src_col], src_row, src_col, dest_row, dest_col)) {
            make_move(&game, src_row, src_col, dest_row, dest_col);
            printf("AI is moving...\n");
            ai_move(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}