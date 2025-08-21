//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *value;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

Card deck[DECK_SIZE];
int deckIndex;

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = (char *)suits[i];
            deck[index].value = (char *)values[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void drawCard(Player *player, int *cardIndex) {
    if (deckIndex >= DECK_SIZE) {
        printf("No cards left in the deck!\n");
        return;
    }

    player->hand[*cardIndex] = deck[deckIndex++];
    (*cardIndex)++;
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player.hand[i].value != NULL) {
            printf("%s of %s, ", player.hand[i].value, player.hand[i].suit);
        }
    }
    printf("\n");
}

void calculateScore(Player *player) {
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(player->hand[i].value, "Jack") == 0) score += 11;
        else if (strcmp(player->hand[i].value, "Queen") == 0) score += 12;
        else if (strcmp(player->hand[i].value, "King") == 0) score += 13;
        else if (strcmp(player->hand[i].value, "Ace") == 0) score += 14;
        else score += atoi(player->hand[i].value) >= 2 ? atoi(player->hand[i].value) : 0;
    }
    player->score = score;
}

void displayScores(Player *players, int numPlayers) {
    printf("Scores:\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d: %d\n", i + 1, players[i].score);
    }
}

int main() {
    int numPlayers;

    printf("Welcome to the Simplified Poker Game!\n");
    printf("Enter the number of players (1 - 4): ");
    scanf("%d", &numPlayers);

    if (numPlayers < 1 || numPlayers > 4) {
        printf("Invalid number of players. Exiting game...\n");
        return 1;
    }

    initializeDeck();
    shuffleDeck();

    Player players[numPlayers];
    memset(players, 0, sizeof(players)); // Initialize players' hands

    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < numPlayers; j++) {
            drawCard(&players[j], &i);
        }
    }

    for (int i = 0; i < numPlayers; i++) {
        printf("\nPlayer %d:\n", i + 1);
        printHand(players[i]);
        calculateScore(&players[i]);
    }

    displayScores(players, numPlayers);

    // Determine the winner
    int winnerIndex = 0;
    for (int i = 1; i < numPlayers; i++) {
        if (players[i].score > players[winnerIndex].score) {
            winnerIndex = i;
        }
    }
    printf("\nPlayer %d wins with a score of %d!\n", winnerIndex + 1, players[winnerIndex].score);
    return 0;
}