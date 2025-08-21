//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8

const char *pieces = " rnbqkpRNBQKP";
int board[SIZE][SIZE] = {
    { -5, -3, -4, -9, -1, -4, -3, -5 },
    { -2, -2,  0,  0,  0,  0, -2, -2 },
    {  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0 },
    {  2,  2,  0,  0,  0,  0,  2,  2 },
    {  5,  3,  4,  9,  1,  4,  3,  5 }
};

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3c ", pieces[board[i][j] + 9]);
        }
        printf("\n");
    }
}

int evaluate_board() {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            score += board[i][j];
        }
    }
    return score;
}

int make_move(int from_x, int from_y, int to_x, int to_y) {
    if (to_x < 0 || to_x >= SIZE || to_y < 0 || to_y >= SIZE || from_x < 0 || from_x >= SIZE || from_y < 0 || from_y >= SIZE) {
        return 0; // Invalid move
    }

    // Move piece
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = 0; // Clear the old position
    return 1; // Move successful
}

void ai_move() {
    int best_move_value = -9999;
    int best_from_x = -1, best_from_y = -1;
    int best_to_x = -1, best_to_y = -1;

    for (int from_x = 0; from_x < SIZE; from_x++) {
        for (int from_y = 0; from_y < SIZE; from_y++) {
            if (board[from_x][from_y] > 0) { // Check only white pieces
                // Try moving to possible locations (simulate simple moves)
                for (int to_x = 0; to_x < SIZE; to_x++) {
                    for (int to_y = 0; to_y < SIZE; to_y++) {
                        if (make_move(from_x, from_y, to_x, to_y)) {
                            int move_value = evaluate_board();
                            if (move_value > best_move_value) {
                                best_move_value = move_value;
                                best_from_x = from_x;
                                best_from_y = from_y;
                                best_to_x = to_x;
                                best_to_y = to_y;
                            }
                            // Undo the move
                            make_move(to_x, to_y, from_x, from_y);
                        }
                    }
                }
            }
        }
    }

    if (best_from_x != -1) {
        make_move(best_from_x, best_from_y, best_to_x, best_to_y);
    }
}

int main() {
    printf("Initial Board:\n");
    print_board();
    
    while (1) {
        // AI makes the move
        ai_move();

        printf("Board after AI's move:\n");
        print_board();

        // Player move (for simplicity, we hardcoded a player move here)
        int from_x, from_y, to_x, to_y;
        printf("Enter your move (from_x from_y to_x to_y): ");
        scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);
        if (make_move(from_x, from_y, to_x, to_y)) {
            printf("Board after your move:\n");
            print_board();
        } else {
            printf("Invalid move, please try again.\n");
        }
    }

    return 0;
}