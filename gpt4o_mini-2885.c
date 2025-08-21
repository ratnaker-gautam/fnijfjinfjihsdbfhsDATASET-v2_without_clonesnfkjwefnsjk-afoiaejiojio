//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    const char* pieces = "rnbqkbnrpppppppp                                PPPPPPPP RNBQKBNR";
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = pieces[i * BOARD_SIZE + j];
        }
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j] == ' ' ? '.' : board[i][j]);
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n");
}

int is_valid_move(char piece, int from_row, int from_col, int to_row, int to_col) {
    // Simple validation for demonstration purposes
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0; // Move is out of bounds
    }
    if (piece == 'P' && (to_row == from_row - 1) && (to_col == from_col)) {
        return 1; // Valid pawn move
    }
    if (piece == 'p' && (to_row == from_row + 1) && (to_col == from_col)) {
        return 1; // Valid pawn move
    }
    return 0; // For now, we validate only pawn movement
}

void make_random_move() {
    int from_row, from_col, to_row, to_col;

    do {
        from_row = rand() % BOARD_SIZE;
        from_col = rand() % BOARD_SIZE;
        to_row = from_row - 1; // Move piece up as an example
        to_col = from_col;
    } while (board[from_row][from_col] == ' ' || !is_valid_move(board[from_row][from_col], from_row, from_col, to_row, to_col));

    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = ' ';
}

int main() {
    srand(time(NULL));
    initialize_board();
    
    char decision;
    
    while (1) {
        print_board();
        printf("Would you like to play as White (W) or Black (B)? ");
        scanf(" %c", &decision);
        
        if (decision == 'W' || decision == 'w') {
            while (1) {
                printf("Your move (e.g., e2 e4): ");
                char from[3], to[3];
                scanf("%s %s", from, to);
                
                // Dummy conversion 
                int from_row = 8 - (from[1] - '0');
                int from_col = from[0] - 'a';
                int to_row = 8 - (to[1] - '0');
                int to_col = to[0] - 'a';
                
                if (is_valid_move(board[from_row][from_col], from_row, from_col, to_row, to_col)) {
                    board[to_row][to_col] = board[from_row][from_col];
                    board[from_row][from_col] = ' ';
                    printf("You made your move!\n");
                } else {
                    printf("Invalid move! Try again.\n");
                    continue;
                }
                make_random_move();
            }
        } else if (decision == 'B' || decision == 'b') {
            while (1) {
                make_random_move();
                print_board();
                
                printf("Your move (e.g., e2 e4): ");
                char from[3], to[3];
                scanf("%s %s", from, to);
                
                // Dummy conversion 
                int from_row = 8 - (from[1] - '0');
                int from_col = from[0] - 'a';
                int to_row = 8 - (to[1] - '0');
                int to_col = to[0] - 'a';
                
                if (is_valid_move(board[from_row][from_col], from_row, from_col, to_row, to_col)) {
                    board[to_row][to_col] = board[from_row][from_col];
                    board[from_row][from_col] = ' ';
                    printf("You made your move!\n");
                } else {
                    printf("Invalid move! Try again.\n");
                    continue;
                }
            }
        } else {
            printf("Invalid choice. Please choose either 'W' or 'B'.\n");
        }
    }
    
    return 0;
}