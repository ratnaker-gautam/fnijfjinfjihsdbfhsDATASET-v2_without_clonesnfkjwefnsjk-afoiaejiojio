//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

void initialize_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    const char *initial_setup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board[i], initial_setup[i]);
    }
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], const char *move) {
    // Just a stub for basic validation. This will need enhancements!
    // For now, only checking format (e.g., e2e4)
    if (strlen(move) != 4) return 0;
    if (move[0] < 'a' || move[0] > 'h' || move[2] < 'a' || move[2] > 'h') return 0;
    if (move[1] < '1' || move[1] > '8' || move[3] < '1' || move[3] > '8') return 0;
    return 1;
}

void make_move(char board[BOARD_SIZE][BOARD_SIZE], const char *move) {
    int from_row = 8 - (move[1] - '0');
    int from_col = move[0] - 'a';
    int to_row = 8 - (move[3] - '0');
    int to_col = move[2] - 'a';

    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = ' ';
}

void random_ai_move(char board[BOARD_SIZE][BOARD_SIZE]) {
    int from_row, from_col, to_row, to_col;

    // Keep searching for a non-empty piece
    do {
        from_row = rand() % BOARD_SIZE;
        from_col = rand() % BOARD_SIZE;
    } while (board[from_row][from_col] == ' ');

    // Randomly pick a destination
    do {
        to_row = rand() % BOARD_SIZE;
        to_col = rand() % BOARD_SIZE;
    } while (!is_valid_move(board, (char[]){ 'a' + from_col, '8' - from_row, 'a' + to_col, '8' - to_row, '\0' }));

    make_move(board, (char[]){ 'a' + from_col, '8' - from_row, 'a' + to_col, '8' - to_row, '\0' });
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char move[5];
    
    srand(time(NULL)); // Seed for random moves
    initialize_board(board);
    
    while (1) {
        print_board(board);
        
        printf("Enter your move (e.g., e2e4): ");
        scanf("%s", move);
        
        if (is_valid_move(board, move)) {
            make_move(board, move);
        } else {
            printf("Invalid move format or out of bounds. Try again.\n");
            continue;
        }
        
        // AI's turn.
        random_ai_move(board);
    }

    return 0;
}