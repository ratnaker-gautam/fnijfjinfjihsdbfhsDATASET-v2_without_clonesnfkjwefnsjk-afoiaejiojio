//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER 'P'
#define AI 'A'
#define WALL '#'

char board[SIZE][SIZE];

void initialize_board();
void print_board();
int is_valid_move(int from_x, int from_y, int to_x, int to_y);
void player_move();
void ai_move();
void place_walls();

int main() {
    srand(time(NULL));
    initialize_board();
    place_walls();

    while (1) {
        print_board();
        player_move();
        ai_move();
    }
    return 0;
}

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    board[0][0] = PLAYER;
    board[SIZE-1][SIZE-1] = AI;
}

void place_walls() {
    for (int i = 1; i < SIZE-1; i++) {
        for (int j = 1; j < SIZE-1; j++) {
            if (rand() % 4 == 0) // 25% chance to place a wall
                board[i][j] = WALL; 
        }
    }
}

void print_board() {
    printf("\nPost-Apocalyptic Chessboard:\n");
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    if (to_x < 0 || to_x >= SIZE || to_y < 0 || to_y >= SIZE) 
        return 0; // Outside the board

    if (board[to_x][to_y] == WALL)
        return 0; // There's a wall

    if (board[to_x][to_y] != EMPTY && board[to_x][to_y] != AI)
        return 0; // Cannot capture own piece

    return 1; // Move is valid
}

void player_move() {
    int from_x, from_y, to_x, to_y;
    printf("Enter your move (from_x from_y to_x to_y): ");
    scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);

    if (is_valid_move(from_x, from_y, to_x, to_y) && board[from_x][from_y] == PLAYER) {
        board[to_x][to_y] = PLAYER;
        board[from_x][from_y] = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

void ai_move() {
    int from_x = SIZE - 1, from_y = SIZE - 1;
    int possible_moves[4][2] = {{1, 0}, {0, 1}, {0, -1}, {-1, 0}};
    int moved = 0;

    for (int i = 0; i < 4; i++) {
        int new_x = from_x + possible_moves[i][0];
        int new_y = from_y + possible_moves[i][1];
        
        if (is_valid_move(from_x, from_y, new_x, new_y)) {
            board[new_x][new_y] = AI;
            board[from_x][from_y] = EMPTY;
            moved = 1;
            break;
        }
    }
    
    if (!moved) {
        printf("AI cannot move!\n");
    }
}