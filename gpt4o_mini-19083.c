//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define BINGO_SIZE 5
#define MAX_NUM 75
#define NUM_CELLS (BINGO_SIZE * BINGO_SIZE)

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_bingo_card(BingoCard *card) {
    int num, idx = 0;
    int random_numbers[MAX_NUM] = {0};

    srand(time(NULL));

    // Fill the card with random numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                num = rand() % MAX_NUM + 1;
            } while (random_numbers[num - 1] != 0);
            random_numbers[num - 1] = 1;
            card->numbers[row][col] = num;
            card->marked[row][col] = 0; // Initialize as not marked
        }
    }
    // Free up some space for the BINGO center
    card->marked[BINGO_SIZE/2][BINGO_SIZE/2] = 1;
}

void print_bingo_card(const BingoCard *card) {
    printf("\033[1;37m"); // Set color to white
    printf("       Cyber Bingo Card\n");
    printf("\033[0m"); // Reset color

    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf("\033[1;32m%d \033[0m", card->numbers[row][col]); // Marked in green
            } else {
                printf("%d ", card->numbers[row][col]); // Default
            }
        }
        printf("\n");
    }
    printf("\n");
}

void mark_number(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = 1; // Mark the number
                return;
            }
        }
    }
}

int check_win(const BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
                return 1; // Player wins
        }
    }
    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])) {
        return 1; // Player wins
    }

    return 0; // No win
}

void play_bingo() {
    BingoCard card;
    initialize_bingo_card(&card);

    printf("\033[1;36mWelcome to Cyber Bingo!\033[0m\n");
    print_bingo_card(&card);
    
    int number, win = 0;

    while (!win) {
        printf("\033[1;35mEnter a number (1-75) to mark, or 0 to quit:\033[0m ");
        scanf("%d", &number);
        if (number == 0) break;

        if (number > 0 && number <= 75) {
            mark_number(&card, number);
            print_bingo_card(&card);
            win = check_win(&card);
            if (win) {
                printf("\033[1;33mYou have achieved BINGO! The system acknowledges your victory.\033[0m\n");
            }
        } else {
            printf("\033[1;31mInvalid number! Please enter a number between 1 and 75.\033[0m\n");
        }
    }

    printf("\033[1;34mExiting the game... SYSTEM FAILURE.\033[0m\n");
}

int main() {
    play_bingo();
    return 0;
}