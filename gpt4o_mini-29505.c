//GPT-4o-mini DATASET v1.0 Category: Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define EMPTY '.'
#define SHIP 'S'
#define HIT 'X'
#define MISS 'O'

void initialize_board(char board[BOARD_SIZE][BOARD_SIZE]);
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
void place_ships(char board[BOARD_SIZE][BOARD_SIZE]);
int is_valid_position(int row, int col, char board[BOARD_SIZE][BOARD_SIZE]);
int get_random_number(int limit);
void take_turn(char board[BOARD_SIZE][BOARD_SIZE]);
int check_game_over(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    srand(time(0)); // Seed for random number generation

    printf("Welcome to the Battleship Game!\n");
    initialize_board(board);
    place_ships(board);

    while (1) {
        print_board(board);
        take_turn(board);
        if (check_game_over(board)) {
            printf("All ships have been sunk! You win!\n");
            break;
        }
    }

    return 0;
}

void initialize_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = EMPTY;
        }
    }
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("   ");
    for (int col = 0; col < BOARD_SIZE; col++) {
        printf("%d ", col);
    }
    printf("\n");
    
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%2d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

void place_ships(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Place three ships randomly on the board
    for (int ships = 0; ships < 3; ships++) {
        int row, col;
        do {
            row = get_random_number(BOARD_SIZE);
            col = get_random_number(BOARD_SIZE);
        } while (!is_valid_position(row, col, board));
        
        board[row][col] = SHIP;
    }
}

int is_valid_position(int row, int col, char board[BOARD_SIZE][BOARD_SIZE]) {
    return (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == EMPTY);
}

int get_random_number(int limit) {
    return rand() % limit;
}

void take_turn(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    
    printf("Enter your attack coordinates (row and column): ");
    scanf("%d %d", &row, &col);
    
    if (is_valid_position(row, col, board) || (board[row][col] == HIT || board[row][col] == MISS)) {
        printf("Invalid coordinates or already attacked! Try again.\n");
        take_turn(board);
        return;
    }
    
    if (board[row][col] == SHIP) {
        printf("Hit!\n");
        board[row][col] = HIT;
    } else {
        printf("Miss!\n");
        board[row][col] = MISS;
    }
}

int check_game_over(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == SHIP) {
                return 0; // Ships still remaining
            }
        }
    }
    return 1; // No ships remaining
}