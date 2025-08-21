//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define MAX_NUM 75

typedef struct {
    int card[SIZE][SIZE];
    bool marked[SIZE][SIZE];
} BingoCard;

void initialize_card(BingoCard *card);
void print_card(BingoCard card);
void call_number(int *called_numbers, int *count);
bool check_winner(BingoCard card);
void mark_number(BingoCard *card, int number);
void play_bingo();

int main() {
    srand(time(NULL));
    printf("Welcome to the Bingo Simulator!\n");
    play_bingo();
    return 0;
}

void initialize_card(BingoCard *card) {
    int i, j, num;
    int ranges[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};
    
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            card->marked[i][j] = false; // Initialize all marked as false
        }
    }
    
    for (i = 0; i < SIZE; i++) {
        int count = 0;
        while (count < SIZE) {
            num = rand() % (ranges[i][1] - ranges[i][0] + 1) + ranges[i][0];
            bool found = false;
            // Check if the number already exists in the column
            for (j = 0; j < i; j++) {
                if (card->card[j][i] == num) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                card->card[count][i] = num;
                count++;
            }
        }
    }
    card->card[2][2] = 0; // Free space
}

void print_card(BingoCard card) {
    printf("BINGO Card:\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card.marked[row][col]) {
                printf("[X] ");
            } else {
                if (card.card[row][col] == 0) {
                    printf("[ ] ");
                } else {
                    printf("[%2d] ", card.card[row][col]);
                }
            }
        }
        printf("\n");
    }
}

void call_number(int *called_numbers, int *count) {
    int number;
    bool unique;
    do {
        unique = true;
        number = rand() % MAX_NUM + 1;
        for (int i = 0; i < *count; i++) {
            if (called_numbers[i] == number) {
                unique = false; // Number has already been called
                break;
            }
        }
    } while (!unique);
    called_numbers[*count] = number;
    (*count)++;
    printf("Called number: %d\n", number);
}

bool check_winner(BingoCard card) {
    // Check rows and columns for a win
    for (int i = 0; i < SIZE; i++) {
        if ((card.marked[i][0] && card.marked[i][1] && card.marked[i][2] && card.marked[i][3] && card.marked[i][4]) ||
            (card.marked[0][i] && card.marked[1][i] && card.marked[2][i] && card.marked[3][i] && card.marked[4][i])) {
            return true;
        }
    }
    // Check diagonals
    if ((card.marked[0][0] && card.marked[1][1] && card.marked[2][2] && card.marked[3][3] && card.marked[4][4]) ||
        (card.marked[0][4] && card.marked[1][3] && card.marked[2][2] && card.marked[3][1] && card.marked[4][0])) {
        return true;
    }

    return false;
}

void mark_number(BingoCard *card, int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card->card[row][col] == number) {
                card->marked[row][col] = true;
            }
        }
    }
}

void play_bingo() {
    BingoCard player_card;
    int called_numbers[MAX_NUM];
    int count = 0;
    bool winner = false;
    
    initialize_card(&player_card);
    
    while (!winner) {
        print_card(player_card);
        call_number(called_numbers, &count);
        mark_number(&player_card, called_numbers[count - 1]);
        winner = check_winner(player_card);
        
        if (winner) {
            printf("Congratulations! You have won Bingo!\n");
        }
    }
}