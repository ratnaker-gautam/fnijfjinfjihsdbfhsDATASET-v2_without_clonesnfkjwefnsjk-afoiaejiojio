//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_SIZE 5
#define MAX_NUM 75
#define CALL_LIST_SIZE 75

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_card(BingoCard *card);
void print_card(BingoCard *card);
int check_winner(BingoCard *card);
void mark_number(BingoCard *card, int number);
int draw_number(int *call_list, int *drawn_count);
void display_winner(int winner);

int main() {
    srand(time(NULL));
    BingoCard player_card;
    int call_list[CALL_LIST_SIZE];
    int drawn_count = 0;
    int drawn_number;
    
    // Initialize the Bingo card
    initialize_card(&player_card);
    print_card(&player_card);

    // Initialize the call list
    for (int i = 0; i < CALL_LIST_SIZE; i++) {
        call_list[i] = i + 1;
    }

    // Shuffle the call list
    for (int i = 0; i < CALL_LIST_SIZE; i++) {
        int j = rand() % CALL_LIST_SIZE;
        int temp = call_list[i];
        call_list[i] = call_list[j];
        call_list[j] = temp;
    }

    // Main game loop
    while (1) {
        drawn_number = draw_number(call_list, &drawn_count);
        if (drawn_number == -1) {
            printf("All numbers have been drawn!\n");
            break;
        }

        printf("Drawn number: %d\n", drawn_number);
        mark_number(&player_card, drawn_number);
        print_card(&player_card);
        
        if (check_winner(&player_card)) {
            display_winner(1);
            break;
        }

        printf("Press Enter for next number or type 'exit' to quit...\n");
        char input[10];
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the game.\n");
            break;
        }
    }

    return 0;
}

void initialize_card(BingoCard *card) {
    memset(card->card, 0, sizeof(card->card));
    memset(card->marked, 0, sizeof(card->marked));

    int num;
    for (int col = 0; col < BINGO_SIZE; col++) {
        int range_start = col * 15 + 1;
        int range_end = range_start + 14;
        int count = 0;

        while (count < BINGO_SIZE) {
            num = rand() % (range_end - range_start + 1) + range_start;
            int already_exists = 0;

            for (int i = 0; i < count; i++) {
                if (card->card[i][col] == num) {
                    already_exists = 1;
                    break;
                }
            }

            if (!already_exists) {
                card->card[count][col] = num;
                count++;
            }
        }
    }
    card->card[2][2] = 0; // Free space
}

void print_card(BingoCard *card) {
    printf("\nBINGO Card:\n");
    printf("-------------------------\n");
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->card[row][col] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", card->card[row][col]);
            }
        }
        printf("\n");
    }
    printf("-------------------------\n");
}

int check_winner(BingoCard *card) {
    // Check rows and columns for win
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] + card->marked[i][1] + card->marked[i][2] +
             card->marked[i][3] + card->marked[i][4]) == 5 ||
            (card->marked[0][i] + card->marked[1][i] + card->marked[2][i] +
             card->marked[3][i] + card->marked[4][i]) == 5) {
            return 1;
        }
    }

    // Check diagonals for win
    if ((card->marked[0][0] + card->marked[1][1] + card->marked[2][2] +
         card->marked[3][3] + card->marked[4][4]) == 5 ||
        (card->marked[0][4] + card->marked[1][3] + card->marked[2][2] +
         card->marked[3][1] + card->marked[4][0]) == 5) {
        return 1;
    }

    return 0;
}

void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->card[i][j] == number) {
                card->marked[i][j] = 1;
                return;
            }
        }
    }
}

int draw_number(int *call_list, int *drawn_count) {
    if (*drawn_count >= CALL_LIST_SIZE) {
        return -1; // All numbers drawn
    }
    return call_list[(*drawn_count)++];
}

void display_winner(int winner) {
    if (winner) {
        printf("Congratulations! You have won the game!\n");
    }
}