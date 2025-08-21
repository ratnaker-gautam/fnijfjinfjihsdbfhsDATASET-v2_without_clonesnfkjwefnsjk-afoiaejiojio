//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define SIZE 10
#define NUM_BOMBS 10

// Data structures
typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int value;
} Cell;

// Function prototypes
void print_board(Cell board[SIZE][SIZE]);
int count_bombs(Cell board[SIZE][SIZE], int x, int y);
int is_valid_move(Cell board[SIZE][SIZE], int x, int y);
int is_game_over(Cell board[SIZE][SIZE]);
void play_game(Cell board[SIZE][SIZE]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    Cell board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].point.x = i;
            board[i][j].point.y = j;
            board[i][j].value = 0;
        }
    }

    // Place the bombs
    for (int i = 0; i < NUM_BOMBS; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y].value != 0);
        board[x][y].value = -1;
    }

    // Count the number of bombs around each cell
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].value == -1) {
                continue;
            }
            board[i][j].value = count_bombs(board, i, j);
        }
    }

    // Play the game
    play_game(board);

    return 0;
}

// Function definitions
void print_board(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].value == -1) {
                printf("💣 ");
            } else if (board[i][j].value == 0) {
                printf("⬜ ");
            } else {
                printf("%d ", board[i][j].value);
            }
        }
        printf("\n");
    }
}

int count_bombs(Cell board[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (x + i < 0 || x + i >= SIZE || y + j < 0 || y + j >= SIZE) {
                continue;
            }
            if (board[x + i][y + j].value == -1) {
                count++;
            }
        }
    }
    return count;
}

int is_valid_move(Cell board[SIZE][SIZE], int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y].value != -1;
}

int is_game_over(Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].value == -1 && board[i][j].value == 0) {
                return 1;
            }
        }
    }
    return 0;
}

void play_game(Cell board[SIZE][SIZE]) {
    int x, y;
    while (!is_game_over(board)) {
        printf("Enter the coordinates of your move (x, y): ");
        scanf("%d %d", &x, &y);
        if (!is_valid_move(board, x, y)) {
            printf("Invalid move!\n");
            continue;
        }
        if (board[x][y].value == -1) {
            printf("Game over! You lost.\n");
            break;
        } else {
            board[x][y].value = 0;
            print_board(board);
        }
    }
}