//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 16

/* A class for a single card in the game */
typedef struct card {
    char *word;
    int score;
} Card;

/* A 2D array to hold the cards */
Card cards[MAX_SIZE][2];

/* Function to initialize the game */
void init_game() {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < 2; j++) {
            cards[i][j].word = (char *) malloc(20 * sizeof(char));
            cards[i][j].score = 0;
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        cards[i][0].word = (char *) malloc(20 * sizeof(char));
        cards[i][1].word = (char *) malloc(20 * sizeof(char));
        cards[i][0].word[0] = i + 'A';
        cards[i][1].word[0] = i + 'A';
    }

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        int score = rand() % 5 + 1;
        cards[i][0].score = score;
        cards[i][1].score = score;
    }
}

/* Function to shuffle the cards */
void shuffle_cards() {
    int i, j, temp;

    for (i = MAX_SIZE - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = cards[i][0].word;
        cards[i][0].word = cards[i - 1][0].word;
        cards[i - 1][0].word = temp;
        temp = cards[i][1].word;
        cards[i][1].word = cards[i - 1][1].word;
        cards[i - 1][1].word = temp;
    }
}

/* Function to display the cards */
void display_cards() {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        printf("Card %c - %s - %d\n", i + 'A', cards[i][0].word, cards[i][0].score);
        printf("     Card %c - %s - %d\n", i + 'A', cards[i][1].word, cards[i][1].score);
    }
}

/* Function to check if two cards are a match */
int is_match(Card *card1, Card *card2) {
    return (strcmp(card1->word, card2->word) == 0);
}

/* Function to check if the game is over */
int is_game_over() {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < 2; j++) {
            if (cards[i][j].score > 0)
                return 0;
        }
    }

    return 1;
}

/* Function to play the game */
void play_game() {
    int i, j, n, p;

    init_game();
    shuffle_cards();
    display_cards();

    while (!is_game_over()) {
        printf("Turn: ");
        scanf("%d", &n);
        p = rand() % 2;
        if (n!= p) {
            printf("Wrong turn!\n");
            continue;
        }

        printf("Card %c - %s - %d\n", n + 'A', cards[n][0].word, cards[n][0].score);
        printf("     Card %c - %s - %d\n", n + 'A', cards[n][1].word, cards[n][1].score);
        printf("What is your guess? (1 or 2)\n");
        scanf("%d", &p);

        if (p == 1) {
            if (is_match(&cards[n][0], &cards[n][1])) {
                printf("Correct!\n");
                cards[n][0].score = 0;
                cards[n][1].score = 0;
            }
            else {
                printf("Incorrect!\n");
            }
        }
        else if (p == 2) {
            printf("Incorrect!\n");
        }
        else {
            printf("Invalid input.\n");
        }
    }

    printf("Game over.\n");
}

/* Function to run the game */
int main() {
    play_game();
    return 0;
}