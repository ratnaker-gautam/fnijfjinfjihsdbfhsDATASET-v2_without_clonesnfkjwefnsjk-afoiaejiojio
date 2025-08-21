//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define SIZE 8

char board[SIZE][SIZE];

void initialize_board() {
    char initial[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = initial[i][j];
        }
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    char piece = board[from_x][from_y];
    
    // Example simplistic rules
    if (piece == EMPTY) return 0;

    // Add more rules based on piece type
    if (piece == 'P') {
        if (from_x - 1 == to_x && from_y == to_y && board[to_x][to_y] == EMPTY) return 1; // Forward move
        if (from_x - 1 == to_x && abs(from_y - to_y) == 1 && board[to_x][to_y] != EMPTY) return 1; // Capture move
    }
    // Add more logic for other pieces' movement rules...

    return 0;
}

void move_piece(int from_x, int from_y, int to_x, int to_y) {
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = EMPTY;
}

void play_game() {
    char input[6];
    while (1) {
        print_board();
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        
        int from_x = 8 - (input[1] - '0');
        int from_y = input[0] - 'a';
        int to_x = 8 - (input[4] - '0');
        int to_y = input[3] - 'a';

        if (is_valid_move(from_x, from_y, to_x, to_y)) {
            move_piece(from_x, from_y, to_x, to_y);
            printf("Move made from %c%d to %c%d\n", input[0], input[1], input[3], input[4]);
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

int main() {
    initialize_board();
    play_game();
    return 0;
}