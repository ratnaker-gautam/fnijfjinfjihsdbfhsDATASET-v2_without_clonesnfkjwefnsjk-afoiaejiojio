//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10

struct card {
    int number;
    char letter;
};

void shuffle(struct card *deck) {
    int i, j, temp;
    for (i = 0; i < MAX_CARDS; i++) {
        for (j = 0; j < MAX_CARDS - i - 1; j++) {
            temp = deck[j].number;
            deck[j].number = deck[j+1].number;
            deck[j+1].number = temp;
        }
    }
}

void print_card(struct card card) {
    printf("%d%c ", card.number, card.letter);
}

int main() {
    srand(time(NULL));
    struct card deck[MAX_CARDS];
    int players[MAX_PLAYERS];
    int num_players = 0;
    char name[20];
    int i, j, k;

    // Initialize deck
    for (i = 0; i < MAX_CARDS; i++) {
        deck[i].number = i + 1;
        deck[i].letter = 'B';
    }

    // Shuffle deck
    shuffle(deck);

    // Get number of players
    printf("How many players? ");
    scanf("%d", &num_players);

    // Get player names
    for (i = 0; i < num_players; i++) {
        printf("Player %d name: ", i+1);
        scanf("%s", name);
        players[i] = i+1;
    }

    // Deal cards
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < 5; j++) {
            printf("Dealing card to %s... ", name);
            k = rand() % MAX_CARDS;
            while (deck[k].letter == 'B') {
                k = rand() % MAX_CARDS;
            }
            deck[k].letter = 'B';
            players[i] += deck[k].number;
            print_card(deck[k]);
            printf("\n");
        }
    }

    // Check for bingo
    for (i = 0; i < num_players; i++) {
        if (players[i] == 15) {
            printf("%s wins!\n", name);
            break;
        }
    }

    return 0;
}