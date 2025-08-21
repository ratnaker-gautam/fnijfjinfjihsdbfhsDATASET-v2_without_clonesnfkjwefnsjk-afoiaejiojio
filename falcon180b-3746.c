//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10
#define MAX_NUMBERS 75

typedef struct {
    int num;
    int marked;
} Card;

typedef struct {
    char name[20];
    int cards[MAX_CARDS];
    int marked[MAX_CARDS];
} Player;

void shuffle(Card *deck, int numCards) {
    int i, j;
    for (i = 0; i < numCards; i++) {
        j = rand() % numCards;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void printCard(Card card) {
    if (card.marked) {
        printf("X ");
    } else {
        printf("%d ", card.num);
    }
}

void printCards(Card *cards, int numCards) {
    int i;
    for (i = 0; i < numCards; i++) {
        printCard(cards[i]);
    }
    printf("\n");
}

void markCard(Card *card, int num) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        if (card[i].num == num) {
            card[i].marked = 1;
            break;
        }
    }
}

void generateCard(Card *card) {
    card->num = rand() % MAX_NUMBERS + 1;
}

int checkWin(Player *player) {
    int i;
    int count = 0;
    for (i = 0; i < MAX_CARDS; i++) {
        if (player->marked[i]) {
            count++;
        }
    }
    return count;
}

int main() {
    int i, j, k;
    srand(time(NULL));
    Card deck[MAX_NUMBERS];
    shuffle(deck, MAX_NUMBERS);
    Card cards[MAX_CARDS];
    int numPlayers;
    printf("Enter number of players: ");
    scanf("%d", &numPlayers);
    Player players[MAX_PLAYERS];
    for (i = 0; i < numPlayers; i++) {
        printf("Enter player %d's name: ", i+1);
        scanf("%s", players[i].name);
        for (j = 0; j < MAX_CARDS; j++) {
            generateCard(deck + j);
            players[i].cards[j] = deck[j].num;
            players[i].marked[j] = 0;
        }
    }
    int playerIndex = 0;
    int numCalled = 0;
    while (numCalled < MAX_NUMBERS) {
        printf("\n%s's turn\n", players[playerIndex].name);
        printCards(deck, MAX_NUMBERS);
        printf("Your cards: ");
        printCards(players[playerIndex].cards, MAX_CARDS);
        printf("Enter number: ");
        scanf("%d", &k);
        if (k > 0 && k <= MAX_NUMBERS) {
            markCard(deck, k);
            numCalled++;
            if (checkWin(&players[playerIndex]) == MAX_CARDS) {
                printf("%s wins!\n", players[playerIndex].name);
                break;
            }
        } else {
            printf("Invalid number.\n");
        }
        playerIndex = (playerIndex + 1) % numPlayers;
    }
    return 0;
}