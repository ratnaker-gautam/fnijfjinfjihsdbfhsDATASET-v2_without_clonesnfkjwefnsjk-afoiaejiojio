//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"♠", "♥", "♦", "♣"};
const char *cyber_terms[] = {"Neon", "Hacker", "Megacorp", "Cyberspace", "Synthwave"};

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    int id;
    char name[20];
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
int deckIndex = 0;

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void createDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].rank = (char *)ranks[j];
            deck[index].suit = (char *)suits[i];
            index++;
        }
    }
}

void dealCards(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[deckIndex++];
    }
}

void printHand(Player *player) {
    printf("%s's hand: ", player->name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s%s ", player->hand[i].rank, player->hand[i].suit);
    }
    printf("\n");
}

void setupPlayer(Player *player, int id) {
    player->id = id;
    sprintf(player->name, "%s_%d", cyber_terms[rand() % 5], id);
}

void cyberPunkIntro() {
    printf("Welcome to the Neon Poker Club.\n");
    printf("In a dystopian world where digital streets end at the edge of the underworld,\n");
    printf("only the bravest souls dare to play a game of chance under the flickering neon lights.\n");
}

int main() {
    srand(time(NULL));

    cyberPunkIntro();
    
    createDeck();
    shuffleDeck();

    Player players[2];
    setupPlayer(&players[0], 1);
    setupPlayer(&players[1], 2);

    dealCards(&players[0]);
    dealCards(&players[1]);

    printHand(&players[0]);
    printHand(&players[1]);

    printf("\nThe game begins! Each player bets in virtual credits...\n");

    // Simulated betting (without real stakes)
    int playerBet[2] = {100, 100};
    printf("%s bets %d credits.\n", players[0].name, playerBet[0]);
    printf("%s matches with %d credits.\n\n", players[1].name, playerBet[1]);
    
    // Reveal winner (randomly for the demo)
    int winner = rand() % 2;
    printf("The winner is: %s!\n", players[winner].name);
    
    // End of program
    printf("Thanks for playing with us in the Cyberpunk world! Keep your credits safe out there!\n");

    return 0;
}