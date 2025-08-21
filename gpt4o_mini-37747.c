//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

    for (int i = 0; i < SIZE; i++) {
        strcpy(board[i], initial_setup[i]);
    }
}

void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j] == ' ' ? '.' : board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int is_valid_move(int start_x, int start_y, int end_x, int end_y) {
    // Simplified validation: Check if the move is within bounds
    if (end_x < 0 || end_x >= SIZE || end_y < 0 || end_y >= SIZE) {
        return 0;
    }
    // Basic check: can't move onto your own piece
    if (board[end_x][end_y] != ' ' && 
        ((board[start_x][start_y] >= 'A' && board[start_x][start_y] <= 'Z' && 
          board[end_x][end_y] >= 'A' && board[end_x][end_y] <= 'Z') ||
         (board[start_x][start_y] >= 'a' && board[start_x][start_y] <= 'z' && 
          board[end_x][end_y] >= 'a' && board[end_x][end_y] <= 'z'))) {
        return 0;
    }
    return 1; // Incomplete: In an actual chess game, the move legality is more complex
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    board[end_x][end_y] = board[start_x][start_y];
    board[start_x][start_y] = ' ';
}

void ai_move() {
    int start_x, start_y, end_x, end_y;

    // Random move generator
    do {
        start_x = rand() % SIZE;
        start_y = rand() % SIZE;
        end_x = rand() % SIZE;
        end_y = rand() % SIZE;
    } while (!is_valid_move(start_x, start_y, end_x, end_y));

    make_move(start_x, start_y, end_x, end_y);
}

int main() {
    srand(time(NULL));
    initialize_board();
    char input[6];
    
    while (1) {
        print_board();
        printf("Enter your move (e.g. e2 e4) or 'exit' to quit: ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        int start_col = input[0] - 'a';
        int start_row = SIZE - (input[1] - '0') - 1;
        int end_col = input[3] - 'a';
        int end_row = SIZE - (input[4] - '0') - 1;

        if (is_valid_move(start_row, start_col, end_row, end_col)) {
            make_move(start_row, start_col, end_row, end_col);
            ai_move();
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}