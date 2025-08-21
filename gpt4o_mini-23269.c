//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define CARDS_PER_PLAYER 5
#define DECK_SIZE 52

typedef struct Card {
    char *rank;
    char *suit;
} Card;

typedef struct Player {
    char name[50];
    Card hand[CARDS_PER_PLAYER];
    int score; // Score can be determined by other factors in a complete game
} Player;

Card deck[DECK_SIZE];
Player players[MAX_PLAYERS];
int playerCount = 0;

// Function to initialize the deck with cards
void initDeck() {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    int index = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[index].rank = (char *)ranks[i];
            deck[index].suit = (char *)suits[j];
            index++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to add a player
void addPlayer() {
    if (playerCount >= MAX_PLAYERS) {
        printf("Cannot add more players. Max players reached.\n");
        return;
    }
    printf("Enter name for player %d: ", playerCount + 1);
    scanf("%s", players[playerCount].name);
    players[playerCount].score = 0; // Initialize score
    playerCount++;
}

// Function to deal cards to players
void dealCards() {
    for (int i = 0; i < playerCount; i++) {
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            players[i].hand[j] = deck[i * CARDS_PER_PLAYER + j];
        }
    }
}

// Function to display players' hands
void displayHands() {
    for (int i = 0; i < playerCount; i++) {
        printf("%s's hand: ", players[i].name);
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            printf("%s of %s ", players[i].hand[j].rank, players[i].hand[j].suit);
        }
        printf("\n");
    }
}

// Main game function to control the flow of the game
int main() {
    initDeck();
    shuffleDeck();

    char choice;
    do {
        printf("Poker Game - Multiplayer\n");
        printf("1. Add Player\n");
        printf("2. Start Game\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf(" %c", &choice);
        
        switch (choice) {
            case '1':
                addPlayer();
                break;

            case '2':
                if (playerCount < 2) {
                    printf("Not enough players to start the game. At least 2 players required.\n");
                } else {
                    dealCards();
                    displayHands();
                    // Here you could implement further game logic such as scoring, rounds, etc.
                }
                break;

            case '3':
                printf("Exiting the game. Goodbye!\n");
                break;

            default:
                printf("Invalid option! Please choose again.\n");
        }
    } while (choice != '3');

    return 0;
}