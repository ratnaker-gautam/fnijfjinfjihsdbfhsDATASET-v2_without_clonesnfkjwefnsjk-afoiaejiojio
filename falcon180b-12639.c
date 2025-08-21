//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10

typedef struct {
    int num;
    char marked;
} Card;

void generateCard(Card* c) {
    c->num = rand() % 75 + 1;
    c->marked = 0;
}

void printCard(Card c) {
    printf("%d ", c.num);
}

int compareCards(Card a, Card b) {
    return a.num - b.num;
}

int main() {
    srand(time(NULL));

    Card cards[MAX_CARDS];
    for (int i = 0; i < MAX_CARDS; i++) {
        generateCard(&cards[i]);
    }

    int numPlayers;
    printf("Enter number of players: ");
    scanf("%d", &numPlayers);

    if (numPlayers > MAX_PLAYERS) {
        printf("Error: Too many players.\n");
        return 1;
    }

    Card playerCards[numPlayers][MAX_CARDS];
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < MAX_CARDS; j++) {
            generateCard(&playerCards[i][j]);
        }
    }

    int turn = 0;
    while (1) {
        printf("\nTurn %d\n", turn + 1);
        for (int i = 0; i < numPlayers; i++) {
            printf("Player %d's cards:\n", i + 1);
            for (int j = 0; j < MAX_CARDS; j++) {
                printCard(playerCards[i][j]);
            }
        }

        Card calledCard;
        scanf("%d", &calledCard.num);

        int winner = -1;
        for (int i = 0; i < numPlayers; i++) {
            int index = -1;
            for (int j = 0; j < MAX_CARDS; j++) {
                if (playerCards[i][j].num == calledCard.num &&!playerCards[i][j].marked) {
                    index = j;
                    break;
                }
            }

            if (index!= -1) {
                playerCards[i][index].marked = 1;
                if (winner == -1 || turn % numPlayers == i) {
                    winner = i;
                }
            }
        }

        if (winner == -1) {
            printf("No winner this turn.\n");
        } else {
            printf("Player %d wins this turn!\n", winner + 1);
        }

        turn++;

        if (turn % numPlayers == 0) {
            printf("\nRound over. Shuffling cards...\n");
            for (int i = 0; i < numPlayers; i++) {
                for (int j = 0; j < MAX_CARDS; j++) {
                    playerCards[i][j].marked = 0;
                }
            }

            for (int i = 0; i < MAX_CARDS; i++) {
                Card temp = cards[i];
                int index = rand() % MAX_CARDS;
                cards[index] = temp;
            }

            turn = 0;
        }
    }

    return 0;
}