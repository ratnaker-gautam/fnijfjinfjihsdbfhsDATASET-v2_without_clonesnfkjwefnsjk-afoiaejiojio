//Falcon-180B DATASET v1.0 Category: Table Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Player {
    char name[50];
    int score;
};

void shuffle(int deck[], int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(int deck[], int n, int *card) {
    *card = deck[--n];
}

void playGame(int deck[], int n, struct Player *players, int numPlayers) {
    int i, j, k, card, highestCard = 0;
    for (i = 0; i < numPlayers; i++) {
        players[i].score = 0;
    }
    for (i = 0; i < n; i++) {
        dealCard(deck, n, &card);
        for (j = 0; j < numPlayers; j++) {
            if (card > players[j].score) {
                highestCard = j;
                break;
            }
        }
        players[highestCard].score += card;
    }
    for (i = 0; i < numPlayers; i++) {
        printf("Player %s has a score of %d\n", players[i].name, players[i].score);
    }
}

int main() {
    int deck[52], n = 52, numPlayers;
    struct Player players[4];
    srand(time(NULL));
    int i, j;
    for (i = 0; i < n; i++) {
        deck[i] = i + 1;
    }
    shuffle(deck, n);
    printf("Enter number of players: ");
    scanf("%d", &numPlayers);
    for (i = 0; i < numPlayers; i++) {
        printf("Enter name of player %d: ", i + 1);
        scanf("%s", players[i].name);
    }
    playGame(deck, n, players, numPlayers);
    return 0;
}