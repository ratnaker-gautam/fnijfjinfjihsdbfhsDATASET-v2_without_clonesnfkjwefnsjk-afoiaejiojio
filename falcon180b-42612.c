//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 1000

// Function to initialize a card with a number and mark it as unmarked
void init_card(int *card, int num) {
    *card = num;
}

// Function to mark a card as marked
void mark_card(int *card) {
    *card = -1;
}

// Function to check if a card is marked
int is_marked(int card) {
    return card == -1;
}

// Function to print a card
void print_card(int card) {
    if (is_marked(card)) {
        printf("X ");
    } else {
        printf("%d ", card);
    }
}

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random bingo card with numbers between 1 and 75
void generate_card(int *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            init_card(&card[i * 5 + j], rand_int(1, 75));
        }
    }
}

// Function to check if a bingo card has won
int check_win(int *card) {
    int win = 0;

    // Check rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (is_marked(&card[i * 5 + j])) {
                count++;
            }
        }
        if (count == 5) {
            win = 1;
            break;
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (is_marked(&card[j * 5 + i])) {
                count++;
            }
        }
        if (count == 5) {
            win = 1;
            break;
        }
    }

    return win;
}

// Function to print a bingo card
void print_bingo_card(int *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            print_card(card[i * 5 + j]);
            printf(" ");
        }
        printf("\n");
    }
}

// Function to play a round of bingo
void play_round(int *card) {
    srand(time(0));
    int num;
    while (1) {
        num = rand_int(1, 75);
        if (!is_marked(&card[num / 5 * 5 + num % 5])) {
            mark_card(&card[num / 5 * 5 + num % 5]);
            if (check_win(card)) {
                printf("Bingo! ");
                break;
            }
        }
    }
}

int main() {
    int card[MAX_CARDS];
    generate_card(card);
    print_bingo_card(card);
    play_round(card);
    return 0;
}