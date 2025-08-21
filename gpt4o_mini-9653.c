//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE] = {
    {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
};

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char piece, int src_x, int src_y, int dest_x, int dest_y) {
    // Basic validation: will return true for any move (to be improved)
    if (src_x < 0 || src_x >= BOARD_SIZE || src_y < 0 || src_y >= BOARD_SIZE ||
        dest_x < 0 || dest_x >= BOARD_SIZE || dest_y < 0 || dest_y >= BOARD_SIZE) {
        return 0;
    }
    return 1;
}

void make_move(int src_x, int src_y, int dest_x, int dest_y) {
    char piece = board[src_x][src_y];
    board[dest_x][dest_y] = piece;
    board[src_x][src_y] = ' ';
}

void ai_move() {
    // AI picks a random piece and makes a random valid move
    // This is a very basic AI, just for demonstration
    for (int i = 0; i < 10; i++) {
        int src_x = rand() % BOARD_SIZE;
        int src_y = rand() % BOARD_SIZE;
        int dest_x = rand() % BOARD_SIZE;
        int dest_y = rand() % BOARD_SIZE;

        if (is_valid_move(board[src_x][src_y], src_x, src_y, dest_x, dest_y)) {
            make_move(src_x, src_y, dest_x, dest_y);
            printf("AI moved %c from (%d, %d) to (%d, %d)\n", board[dest_x][dest_y], src_x, src_y, dest_x, dest_y);
            return;
        }
    }
}

int main() {
    char move[5];
    int src_x, src_y, dest_x, dest_y;

    while (1) {
        print_board();
        printf("Enter your move (e.g., e2 e4) or 'quit' to exit: ");
        fgets(move, sizeof(move), stdin);
        
        if (strcmp(move, "quit\n") == 0) {
            break;
        }
        
        // Parse move
        if (sscanf(move, "%c%d %c%d", &src_x, &src_y, &dest_x, &dest_y) == 4) {
            src_x = 8 - (src_y - '0'); // Convert to matrix coordinates
            src_y = src_x - 'a';       // Convert to matrix coordinates
            dest_x = 8 - (dest_y - '0');
            dest_y = dest_x - 'a';

            if (is_valid_move(board[src_x][src_y], src_x, src_y, dest_x, dest_y)) {
                make_move(src_x, src_y, dest_x, dest_y);
            } else {
                printf("Invalid move. Try again.\n");
                continue;
            }
        } else {
            printf("Invalid input format. Use 'quit' to exit or format: 'e2 e4'.\n");
            continue;
        }

        // AI's turn
        ai_move();
    }

    printf("Thank you for playing!\n");
    return 0;
}