//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 8

char board[SIZE][SIZE];

void initialize_board() {
    const char *initial_setup[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = initial_setup[i][j];
}

void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int row = 0; row < SIZE; row++) {
        printf("%d|", 8 - row);
        for (int col = 0; col < SIZE; col++)
            printf("%c ", board[row][col]);
        printf("\n");
    }
    printf(" +----------------\n");
}

bool is_valid_move(int from_row, int from_col, int to_row, int to_col) {
    char piece = board[from_row][from_col];
    if (piece == ' ') return false; // No piece to move
    // Add additional rules for each piece type here...
    return true; // Basic validation
}

void make_move(int from_row, int from_col, int to_row, int to_col) {
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = ' ';
}

bool player_move() {
    char from_col, to_col;
    int from_row, to_row;

    printf("Enter move (e.g., e2 e4): ");
    scanf(" %c%d %c%d", &from_col, &from_row, &to_col, &to_row);
    from_row = 8 - from_row; // Adjust for array index
    to_row = 8 - to_row;
    from_col = from_col - 'a'; // Convert to index
    to_col = to_col - 'a';

    if (is_valid_move(from_row, from_col, to_row, to_col)) {
        make_move(from_row, from_col, to_row, to_col);
        return true;
    } else {
        printf("Invalid move. Try again.\n");
        return false;
    }
}

void random_move() {
    srand(time(NULL));
    int from_row, from_col, to_row, to_col;

    for (int i = 0; i < 1000; i++) { // Attempt random moves
        from_row = rand() % SIZE;
        from_col = rand() % SIZE;
        to_row = rand() % SIZE;
        to_col = rand() % SIZE;
        if (is_valid_move(from_row, from_col, to_row, to_col)) {
            make_move(from_row, from_col, to_row, to_col);
            break; // Make the first valid random move
        }
    }
}

void game_loop() {
    bool is_player_turn = true;
    
    while (true) {
        print_board();
        if (is_player_turn) {
            while (!player_move());
        } else {
            random_move();
        }
        is_player_turn = !is_player_turn; // Toggle turn
    }
}

int main() {
    initialize_board();
    game_loop();
    return 0;
}