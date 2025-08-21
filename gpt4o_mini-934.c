//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

void initialize_board(int board[BINGO_SIZE][BINGO_SIZE]);
void print_board(int board[BINGO_SIZE][BINGO_SIZE]);
void draw_number(int *numbers, int *index);
int check_bingo(int board[BINGO_SIZE][BINGO_SIZE]);
void mark_number(int board[BINGO_SIZE][BINGO_SIZE], int number);
void play_game();

int main() {
    play_game();
    return 0;
}

void initialize_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    int number, col, row;
    int numbers[BINGO_NUMBERS] = {0};
    
    // Seed random number generator
    srand(time(NULL));
    
    // Populate board with unique numbers
    for (col = 0; col < BINGO_SIZE; col++) {
        for (row = 0; row < BINGO_SIZE; row++) {
            do {
                // Generate unique numbers for each column range
                if (col == 0) number = rand() % 15 + 1; // 1-15
                else if (col == 1) number = rand() % 15 + 16; // 16-30
                else if (col == 2) number = rand() % 15 + 31; // 31-45
                else if (col == 3) number = rand() % 15 + 46; // 46-60
                else number = rand() % 15 + 61; // 61-75
            } while (numbers[number] != 0);
            numbers[number] = 1;
            board[row][col] = number;
        }
    }
    board[2][2] = 0; // Free space in the center of a Bingo board
}

void print_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (board[row][col] == -1) 
                printf(" *  ");
            else 
                printf("%2d  ", board[row][col]);
        }
        printf("\n");
    }
}

void draw_number(int *numbers, int *index) {
    int drawn_number;
    do {
        drawn_number = rand() % BINGO_NUMBERS + 1;
    } while (numbers[drawn_number] != 0);

    numbers[drawn_number] = 1;
    (*index)++;
    printf("Drawn Number: %d\n", drawn_number);
}

int check_bingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((board[i][0] == -1 && board[i][1] == -1 && board[i][2] == -1 && 
             board[i][3] == -1 && board[i][4] == -1) ||
            (board[0][i] == -1 && board[1][i] == -1 && board[2][i] == -1 && 
             board[3][i] == -1 && board[4][i] == -1)) {
            return 1;
        }
    }
    // Check diagonals
    if ((board[0][0] == -1 && board[1][1] == -1 && board[2][2] == -1 && 
         board[3][3] == -1 && board[4][4] == -1) ||
        (board[0][4] == -1 && board[1][3] == -1 && board[2][2] == -1 && 
         board[3][1] == -1 && board[4][0] == -1)) {
        return 1;
    }
    return 0;
}

void mark_number(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (board[row][col] == number) {
                board[row][col] = -1; // Mark as called
            }
        }
    }
}

void play_game() {
    int board[BINGO_SIZE][BINGO_SIZE];
    int drawn_numbers[BINGO_NUMBERS + 1] = {0};
    int round = 1;

    printf("Welcome to the C Bingo Simulator!\n");
    initialize_board(board);
    print_board(board);
    
    while (1) {
        printf("\nRound %d:\n", round);
        int drawn_index = 0;

        draw_number(drawn_numbers, &drawn_index);
        mark_number(board, drawn_index);
        print_board(board);

        if (check_bingo(board)) {
            printf("BINGO! You've won in %d rounds!\n", round);
            break;
        }
        
        round++;
        sleep(1); // Pause for dramatic effect!
    }
}