//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CARD_COUNT 52
#define HAND_SIZE 5

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handSize;
} Player;

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

Card deck[CARD_COUNT];
int topCard = 0;

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[index].rank = (char *)ranks[i];
            deck[index].suit = (char *)suits[j];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < CARD_COUNT; i++) {
        int randIndex = rand() % CARD_COUNT;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
    topCard = 0;
}

Card drawCard() {
    return deck[topCard++];
}

void addCardToPlayer(Player *player, Card card) {
    if (player->handSize < HAND_SIZE) {
        player->hand[player->handSize++] = card;
    }
}

void printHand(Player *player) {
    printf("Player's Hand: ");
    for (int i = 0; i < player->handSize; i++) {
        printf("%s of %s", player->hand[i].rank, player->hand[i].suit);
        if (i < player->handSize - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int calculateHandValue(Player *player) {
    int value = 0, aceCount = 0;
    for (int i = 0; i < player->handSize; i++) {
        if (player->hand[i].rank[0] >= '2' && player->hand[i].rank[0] <= '9') {
            value += player->hand[i].rank[0] - '0';
        } else if (player->hand[i].rank[0] == 'A') {
            aceCount++;
            value += 11; // Initially treating Ace as 11
        } else {
            value += 10; // For face cards
        }
    }

    while (value > 21 && aceCount) {
        value -= 10; // Treat Ace as 1
        aceCount--;
    }
    return value;
}

void playGame() {
    Player player = {.handSize = 0};
    Player dealer = {.handSize = 0};

    printf("Welcome to the Poker Game!\n");

    // Initial setup
    addCardToPlayer(&player, drawCard());
    addCardToPlayer(&dealer, drawCard());
    addCardToPlayer(&player, drawCard());
    addCardToPlayer(&dealer, drawCard());

    while (1) {
        printHand(&player);
        int playerValue = calculateHandValue(&player);
        if (playerValue > 21) {
            printf("Bust! You exceeded 21. Dealer wins!\n");
            return;
        }

        printf("Your hand value: %d\n", playerValue);
        printf("Do you want to hit (h) or stand (s)? ");
        
        char choice;
        scanf(" %c", &choice);

        if (choice == 'h') {
            Card newCard = drawCard();
            addCardToPlayer(&player, newCard);
            printf("You drew: %s of %s\n", newCard.rank, newCard.suit);
        } else if (choice == 's') {
            break; // End player's turn
        } else {
            printf("Invalid choice! Please choose again.\n");
        }
    }

    // Dealer's turn
    while (calculateHandValue(&dealer) < 17) {
        addCardToPlayer(&dealer, drawCard());
    }

    printf("\nDealer's Hand: ");
    printHand(&dealer);

    int playerValue = calculateHandValue(&player);
    int dealerValue = calculateHandValue(&dealer);

    printf("Final Results:\n");
    printf("Your hand value: %d\n", playerValue);
    printf("Dealer's hand value: %d\n", dealerValue);

    if (dealerValue > 21 || playerValue > dealerValue) {
        printf("You win!\n");
    } else if (playerValue < dealerValue) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    playGame();
    return 0;
}