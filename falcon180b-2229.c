//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // number of cards
#define NUM_CARDS 5 // number of pairs

char **cards; // array of cards
int matches = 0; // number of matches found
int attempts = 0; // number of attempts

void init_cards() {
    cards = malloc(SIZE * sizeof(char*));
    for (int i = 0; i < SIZE; i++) {
        cards[i] = malloc(64 * sizeof(char));
        sprintf(cards[i], "Card %d", i + 1);
    }
}

void shuffle_cards() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        int j = rand() % SIZE;
        char *temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void print_cards() {
    for (int i = 0; i < SIZE; i++) {
        printf("%s\n", cards[i]);
    }
}

int check_match(int card1, int card2) {
    if (strcmp(cards[card1], cards[card2]) == 0) {
        return 1;
    }
    return 0;
}

void game() {
    init_cards();
    shuffle_cards();
    int card1, card2;
    while (matches < NUM_CARDS) {
        print_cards();
        printf("Attempts: %d\n", attempts);
        printf("Matches: %d\n", matches);
        scanf("%d %d", &card1, &card2);
        if (check_match(card1, card2)) {
            matches++;
        } else {
            attempts++;
            flip_cards(card1, card2);
        }
    }
    printf("Congratulations! You found all the matches in %d attempts.\n", attempts);
}

void flip_cards(int card1, int card2) {
    char *temp = cards[card1];
    cards[card1] = cards[card2];
    cards[card2] = temp;
}

int main() {
    game();
    return 0;
}