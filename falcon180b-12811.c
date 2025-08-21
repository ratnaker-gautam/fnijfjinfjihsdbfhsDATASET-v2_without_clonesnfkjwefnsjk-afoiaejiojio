//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 4
#define NUM_CARDS (ROWS * COLS)

void init_deck(char deck[NUM_CARDS]);
void print_deck(char deck[NUM_CARDS]);
void shuffle_deck(char deck[NUM_CARDS]);
int check_match(char card1, char card2);

int main() {
    char deck[NUM_CARDS];
    int num_matches = 0;
    int i, j;
    
    srand(time(NULL));
    init_deck(deck);
    print_deck(deck);
    shuffle_deck(deck);
    
    for (i = 0; i < NUM_CARDS - 1; i++) {
        for (j = i + 1; j < NUM_CARDS; j++) {
            if (check_match(deck[i], deck[j])) {
                num_matches++;
                deck[j] = '*';
            }
        }
    }
    
    print_deck(deck);
    printf("Number of matches: %d\n", num_matches);
    
    return 0;
}

void init_deck(char deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i] = (char) ('A' + (i % 13));
    }
}

void print_deck(char deck[NUM_CARDS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", deck[i * COLS + j]);
        }
        printf("\n");
    }
}

void shuffle_deck(char deck[NUM_CARDS]) {
    int i, j, temp;
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int check_match(char card1, char card2) {
    if (card1 == card2) {
        return 1;
    } else {
        return 0;
    }
}