//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define NUM_CARDS 16

int deck[NUM_CARDS];
int cards_left;
int matches;
int attempts;

void init_deck() {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i] = i + 1;
    }
    for (i = 0; i < NUM_CARDS / 2; i++) {
        int j = rand() % NUM_CARDS;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
    for (i = 0; i < NUM_CARDS; i++) {
        printf("%d ", deck[i]);
    }
    printf("\n");
    srand(time(NULL));
    shuffle_deck();
}

void shuffle_deck() {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void draw_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == 0 && j == 0) {
                printf(" ");
            } else if (i == 0 && j == COLS - 1) {
                printf("%d ", deck[0]);
            } else if (i == ROWS - 1 && j == 0) {
                printf("%d ", deck[1]);
            } else if (i == ROWS - 1 && j == COLS - 1) {
                printf("%d ", deck[2]);
            } else if (i == ROWS - 2 && j == COLS - 2) {
                printf("%d ", deck[3]);
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int is_match(int card1, int card2) {
    return card1 == card2;
}

int play_game() {
    int choice1, choice2;
    int i;
    for (i = 0; i < NUM_CARDS - 1; i++) {
        printf("Turn %d\n", i + 1);
        draw_board();
        printf("Choose card 1: ");
        scanf("%d", &choice1);
        printf("Choose card 2: ");
        scanf("%d", &choice2);
        if (is_match(deck[choice1], deck[choice2])) {
            matches++;
            printf("Match!\n");
        } else {
            attempts++;
            printf("No match, try again.\n");
            deck[choice1] = deck[NUM_CARDS - 1];
            deck[choice2] = deck[NUM_CARDS - 1];
            draw_board();
        }
    }
    return matches;
}

int main() {
    int score;
    init_deck();
    score = play_game();
    printf("You made %d matches out of %d attempts.\n", score, attempts);
    return 0;
}