//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

char board[SIZE][SIZE];

void initialize_board() {
    const char* initial[] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = initial[i][j];
        }
    }
}

void print_board() {
    printf("\n  a b c d e f g h\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(int start_x, int start_y, int end_x, int end_y, char player) {
    char piece = board[start_x][start_y];
    
    // Simple validation based on piece type (not comprehensive)
    if ((player == WHITE && islower(piece)) || (player == BLACK && isupper(piece))) {
        return false;
    }

    if (piece == 'p') {
        return (start_x == end_x && end_y == start_y + 1 && board[end_x][end_y] == EMPTY) ||
               (start_x == end_x && start_y == 1 && end_y == start_y + 2 && board[end_x][end_y] == EMPTY);
    } else if (piece == 'P') {
        return (start_x == end_x && end_y == start_y - 1 && board[end_x][end_y] == EMPTY) ||
               (start_x == end_x && start_y == 6 && end_y == start_y - 2 && board[end_x][end_y] == EMPTY);
    }

    // Add more piece movement logic here...

    return false;
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    board[end_x][end_y] = board[start_x][start_y];
    board[start_x][start_y] = EMPTY;
}

void parse_move(char* move, int* start_x, int* start_y, int* end_x, int* end_y) {
    int start_col = move[0] - 'a';
    int start_row = move[1] - '1';
    int end_col = move[3] - 'a';
    int end_row = move[4] - '1';

    *start_x = start_row;
    *start_y = start_col;
    *end_x = end_row;
    *end_y = end_col;
}

int main() {
    initialize_board();
    char move[6];
    char current_player = WHITE;
    bool game_over = false;

    while (!game_over) {
        print_board();
        printf("%s's turn, enter your move (e.g., e2-e4): ", (current_player == WHITE) ? "White" : "Black");
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0; // Remove newline

        int start_x, start_y, end_x, end_y;
        parse_move(move, &start_x, &start_y, &end_x, &end_y);

        if (is_valid_move(start_x, start_y, end_x, end_y, current_player)) {
            make_move(start_x, start_y, end_x, end_y);
            current_player = (current_player == WHITE) ? BLACK : WHITE;
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}