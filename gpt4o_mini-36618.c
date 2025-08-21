//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

char board[SIZE][SIZE];

void init_board() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = EMPTY;
        }
    }
    // Set initial positions (only pawns for simplicity)
    for (int j = 0; j < SIZE; ++j) {
        board[1][j] = WHITE;
        board[6][j] = BLACK;
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; ++i) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int start_x, int start_y, int end_x, int end_y, char player) {
    // Basic move validation for pawns
    if (board[start_x][start_y] != player) {
        return 0;
    }
    if (player == WHITE) {
        if (start_x == 1) {
            if (end_x == start_x + 1 && start_y == end_y) return 1; // Move forward
            if (end_x == start_x + 2 && start_y == end_y) return 1; // Double move
            if (end_x == start_x + 1 && (start_y == end_y - 1 || start_y == end_y + 1) && board[end_x][end_y] == BLACK) return 1; // Capture
        }
    } else {
        if (start_x == 6) {
            if (end_x == start_x - 1 && start_y == end_y) return 1; // Move forward
            if (end_x == start_x - 2 && start_y == end_y) return 1; // Double move
            if (end_x == start_x - 1 && (start_y == end_y - 1 || start_y == end_y + 1) && board[end_x][end_y] == WHITE) return 1; // Capture
        }
    }
    return 0;
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    board[end_x][end_y] = board[start_x][start_y];
    board[start_x][start_y] = EMPTY;
}

void ai_move() {
    srand(time(NULL));
    int start_x, start_y, end_x, end_y;

    while(1) {
        start_x = rand() % SIZE;
        start_y = rand() % SIZE;
        end_x = start_x + (rand() % 3 - 1); // Random -1, 0, or +1 for x
        end_y = start_y + (rand() % 3 - 1); // Random -1, 0, or +1 for y

        if (end_x >= 0 && end_x < SIZE && end_y >= 0 && end_y < SIZE && 
            is_valid_move(start_x, start_y, end_x, end_y, BLACK)) {
            make_move(start_x, start_y, end_x, end_y);
            break;
        }
    }
}

int main() {
    init_board();
    char input[10];
    
    while (1) {
        print_board();
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        int start_x = SIZE - (input[1] - '0') - 1;
        int start_y = input[0] - 'a';
        int end_x = SIZE - (input[4] - '0') - 1;
        int end_y = input[3] - 'a';

        if (is_valid_move(start_x, start_y, end_x, end_y, WHITE)) {
            make_move(start_x, start_y, end_x, end_y);
            ai_move();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}