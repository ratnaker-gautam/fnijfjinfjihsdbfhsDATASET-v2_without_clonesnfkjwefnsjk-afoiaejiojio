//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4  // Size of the board (4x4)
#define CARD_COUNT (SIZE * SIZE / 2)  // Total number of different cards

typedef struct {
    char value;
    bool matched;
} Card;

void initialize_board(Card board[SIZE][SIZE]);
void shuffle_board(Card board[SIZE][SIZE]);
void print_board(Card board[SIZE][SIZE], bool reveal[SIZE][SIZE]);
bool is_valid_input(int row, int col);
void reveal_card(Card board[SIZE][SIZE], bool reveal[SIZE][SIZE], int row, int col);
bool check_match(Card board[SIZE][SIZE], int first_row, int first_col, int second_row, int second_col);
bool is_game_over(Card board[SIZE][SIZE]);
void play_game();

int main() {
    srand(time(0));  // Seed random number generator
    play_game();     // Start the game
    return 0;
}

void play_game() {
    Card board[SIZE][SIZE];
    initialize_board(board);

    bool reveal[SIZE][SIZE] = {{false}};
    int first_row, first_col, second_row, second_col;
    bool first_choice = true;

    while (!is_game_over(board)) {
        print_board(board, reveal);
        if (first_choice) {
            printf("Select the first card (row col): ");
            scanf("%d %d", &first_row, &first_col);
            if (!is_valid_input(first_row, first_col) || reveal[first_row][first_col]) {
                printf("Invalid selection! Please try again.\n");
                continue;
            }
            reveal_card(board, reveal, first_row, first_col);
            first_choice = false;
        } else {
            printf("Select the second card (row col): ");
            scanf("%d %d", &second_row, &second_col);
            if (!is_valid_input(second_row, second_col) || reveal[second_row][second_col]) {
                printf("Invalid selection! Please try again.\n");
                continue;
            }
            reveal_card(board, reveal, second_row, second_col);
            if (check_match(board, first_row, first_col, second_row, second_col)) {
                printf("It's a match!\n");
                board[first_row][first_col].matched = true;
                board[second_row][second_col].matched = true;
            } else {
                printf("Not a match!\n");
                reveal[first_row][first_col] = false;
                reveal[first_row][first_col] = false;
            }
            first_choice = true;
        }
    }
    printf("Congratulations, you've matched all the cards!\n");
}

void initialize_board(Card board[SIZE][SIZE]) {
    char values[CARD_COUNT] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D', 'E', 'E', 'F', 'F'};
    shuffle_board(board);

    int index = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].value = values[index];
            board[i][j].matched = false;
            index++;
        }
    }
}

void shuffle_board(Card board[SIZE][SIZE]) {
    for (int i = 0; i < 100; i++) {
        int x1 = rand() % SIZE, y1 = rand() % SIZE;
        int x2 = rand() % SIZE, y2 = rand() % SIZE;
        Card temp = board[x1][y1];
        board[x1][y1] = board[x2][y2];
        board[x2][y2] = temp;
    }
}

void print_board(Card board[SIZE][SIZE], bool reveal[SIZE][SIZE]) {
    printf("\nCurrent board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (reveal[i][j] || board[i][j].matched) {
                printf("%c ", board[i][j].value);
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

bool is_valid_input(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

void reveal_card(Card board[SIZE][SIZE], bool reveal[SIZE][SIZE], int row, int col) {
    reveal[row][col] = true;
}

bool check_match(Card board[SIZE][SIZE], int first_row, int first_col, int second_row, int second_col) {
    return board[first_row][first_col].value == board[second_row][second_col].value;
}

bool is_game_over(Card board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!board[i][j].matched) {
                return false;
            }
        }
    }
    return true;
}