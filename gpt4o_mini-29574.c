//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8
#define WHITE 0
#define BLACK 1

typedef struct {
    char piece;
    int color; // 0 for White, 1 for Black
} Cell;

Cell board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    const char* initial_position[BOARD_SIZE][BOARD_SIZE] = {
        {"r", "n", "b", "q", "k", "b", "n", "r"},
        {"p", "p", "p", "p", "p", "p", "p", "p"},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {"P", "P", "P", "P", "P", "P", "P", "P"},
        {"R", "N", "B", "Q", "K", "B", "N", "R"}
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = initial_position[i][j][0];
            board[i][j].color = (i < 2) ? BLACK : WHITE;
        }
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].piece);
        }
        printf("\n");
    }
}

int is_empty(int x, int y) {
    return board[x][y].piece == ' ';
}

int is_valid_move(int from_x, int from_y, int to_x, int to_y, int color) {
    // Simplified legal move check: just check if destination is empty or occupied by opponent
    return (to_x >= 0 && to_x < BOARD_SIZE && to_y >= 0 && to_y < BOARD_SIZE &&
            (is_empty(to_x, to_y) || board[to_x][to_y].color != color));
}

void get_random_move(int* from_x, int* from_y, int* to_x, int* to_y, int color) {
    int valid = 0;

    while (!valid) {
        *from_x = rand() % BOARD_SIZE;
        *from_y = rand() % BOARD_SIZE;

        if (board[*from_x][*from_y].color == color) {
            *to_x = rand() % BOARD_SIZE;
            *to_y = rand() % BOARD_SIZE;
            valid = is_valid_move(*from_x, *from_y, *to_x, *to_y, color);
        }
    }
}

void ai_move() {
    int from_x, from_y, to_x, to_y;
    get_random_move(&from_x, &from_y, &to_x, &to_y, BLACK);
    // Move the piece
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y].piece = ' ';
}

void player_move() {
    char move[5];
    int from_x, from_y, to_x, to_y;

    printf("Enter your move (e.g., e2e4): ");
    scanf("%s", move);

    from_x = 8 - (move[1] - '0'); // convert to array indexes
    from_y = move[0] - 'a'; // convert to array indexes
    to_x = 8 - (move[3] - '0'); // convert to array indexes
    to_y = move[2] - 'a'; // convert to array indexes

    if (is_valid_move(from_x, from_y, to_x, to_y, WHITE)) {
        // Move the piece
        board[to_x][to_y] = board[from_x][from_y];
        board[from_x][from_y].piece = ' ';
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_board();

    while (1) {
        print_board();
        player_move();
        ai_move(); // Make AI move after the player
    }

    return 0;
}