//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int board[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_board(BingoCard* card);
void print_board(BingoCard* card);
void mark_number(BingoCard* card, int number);
int check_bingo(BingoCard* card);
void draw_number(int* number);
void generate_bingo_call(int* numbers, int length);
void play_bingo(BingoCard* card);

int main() {
    BingoCard card;
    int play_again = 1;

    srand(time(NULL));

    while (play_again) {
        initialize_board(&card);
        print_board(&card);
        printf("Starting Bingo Game!\n");
        play_bingo(&card);
        printf("Do you want to play again? (1 for Yes, 0 for No): ");
        scanf("%d", &play_again);
    }

    printf("Thank you for playing Bingo!\n");
    return 0;
}

void initialize_board(BingoCard* card) {
    int col, number;

    // Initialize marked array
    for (col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            card->marked[row][col] = 0;
        }
    }

    // Fill the board with random unique numbers
    for (col = 0; col < BINGO_SIZE; col++) {
        int numbers_in_col = 0;
        int col_min = col * 15 + 1;
        int col_max = col_min + 14;

        while (numbers_in_col < BINGO_SIZE) {
            number = rand() % (col_max - col_min + 1) + col_min;
            int found = 0;

            // Check if number already exists
            for (int row = 0; row < BINGO_SIZE; row++) {
                if (card->board[row][col] == number) {
                    found = 1;
                    break;
                }
            }

            if (!found) {
                card->board[numbers_in_col][col] = number;
                numbers_in_col++;
            }
        }
    }

    // Set the center space to 'Free'
    card->board[2][2] = 0;  // 0 represents 'Free'
}

void print_board(BingoCard* card) {
    printf("\nYour Bingo Card:\n");
    printf(" B   I   N   G   O\n");
    
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf(" *  ");
            } else if (card->board[row][col] == 0) {
                printf(" F  ");  // Free space
            } else {
                printf("%2d  ", card->board[row][col]);
            }
        }
        printf("\n");
    }
}

void mark_number(BingoCard* card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->board[row][col] == number) {
                card->marked[row][col] = 1;
                printf("Marked: %d\n", number);
                return;
            }
        }
    }
    printf("Number %d not on the card.\n", number);
}

int check_bingo(BingoCard* card) {
    // Check rows for Bingo
    for (int row = 0; row < BINGO_SIZE; row++) {
        if (card->marked[row][0] && card->marked[row][1] && 
            card->marked[row][2] && card->marked[row][3] &&
            card->marked[row][4]) {
            return 1; // Bingo found
        }
    }

    // Check columns for Bingo
    for (int col = 0; col < BINGO_SIZE; col++) {
        if (card->marked[0][col] && card->marked[1][col] && 
            card->marked[2][col] && card->marked[3][col] &&
            card->marked[4][col]) {
            return 1; // Bingo found
        }
    }

    // Check diagonals
    if (card->marked[0][0] && card->marked[1][1] &&
        card->marked[2][2] && card->marked[3][3] &&
        card->marked[4][4]) {
        return 1; // Bingo found
    }

    if (card->marked[0][4] && card->marked[1][3] &&
        card->marked[2][2] && card->marked[3][1] &&
        card->marked[4][0]) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

void draw_number(int* number) {
    *number = rand() % MAX_NUMBER + 1;
}

void generate_bingo_call(int* numbers, int length) {
    int found;
    for (int i = 0; i < length; i++) {
        do {
            found = 0;
            draw_number(&numbers[i]);
            for (int j = 0; j < i; j++) {
                if (numbers[j] == numbers[i]) {
                    found = 1;
                    break;
                }
            }
        } while (found);
    }
}

void play_bingo(BingoCard* card) {
    int number, numbers[MAX_NUMBER], length = MAX_NUMBER;
    
    while (1) {
        if (check_bingo(card)) {
            print_board(card);
            printf("Bingo! You've won!\n");
            break;
        }

        draw_number(&number);
        printf("Drawn Number: %d\n", number);
        mark_number(card, number);
        print_board(card);
        printf("Continue? (1 for Yes, 0 for No): ");
        int cont;
        scanf("%d", &cont);
        if (!cont) {
            break;
        }
    }
}