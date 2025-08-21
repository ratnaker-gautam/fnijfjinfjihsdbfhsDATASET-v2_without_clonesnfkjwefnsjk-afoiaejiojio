//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 5
#define NUM_CARDS (ROWS * COLS)

typedef struct {
    char value;
    int is_revealed;
} Card;

void init_deck(Card deck[NUM_CARDS]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].value = '2' + (char) rand() % 10;
        deck[i].is_revealed = 0;
    }
}

void print_deck(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (deck[i].is_revealed) {
            printf("%c ", deck[i].value);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

int get_user_choice() {
    char choice;
    printf("Enter your choice (row col): ");
    scanf("%c %c", &choice, &choice);
    return (int) choice - (int) '0';
}

int main() {
    Card deck[NUM_CARDS];
    init_deck(deck);

    int num_moves = 0;
    while (1) {
        printf("Deck:\n");
        print_deck(deck);
        int choice = get_user_choice();

        if (deck[choice].is_revealed) {
            printf("Card already revealed.\n");
        } else {
            num_moves++;
            if (deck[choice].value == '2') {
                printf("Match!\n");
            } else {
                deck[choice].is_revealed = 1;
                printf("No match.\n");
            }
            if (num_moves == NUM_CARDS / 2) {
                printf("You win!\n");
                break;
            }
        }
    }

    return 0;
}