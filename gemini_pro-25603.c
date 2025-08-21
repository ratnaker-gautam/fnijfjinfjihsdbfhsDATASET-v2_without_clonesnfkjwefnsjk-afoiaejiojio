//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The deck of cards
char deck[52] = {
    'A', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K',
    'A', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K',
    'A', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K',
    'A', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K'
};

// The player's hand
char hand[10];

// The dealer's hand
char dealer[10];

// The current card being played
char currentCard;

// The number of cards in the deck
int deckSize = 52;

// The number of cards in the player's hand
int handSize = 0;

// The number of cards in the dealer's hand
int dealerSize = 0;

// The player's score
int playerScore = 0;

// The dealer's score
int dealerScore = 0;

// The game state
enum gameState {
    PLAYING,
    PLAYER_BUST,
    DEALER_BUST,
    PLAYER_WIN,
    DEALER_WIN,
    TIE
};

// The current game state
enum gameState state = PLAYING;

// Function to shuffle the deck
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < deckSize; i++) {
        int r = rand() % deckSize;
        char temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to deal a card
char dealCard() {
    char card = deck[deckSize - 1];
    deckSize--;
    return card;
}

// Function to add a card to the player's hand
void addCardToHand(char card) {
    hand[handSize] = card;
    handSize++;
}

// Function to add a card to the dealer's hand
void addCardToDealer(char card) {
    dealer[dealerSize] = card;
    dealerSize++;
}

// Function to calculate the score of a hand
int calculateScore(char hand[]) {
    int score = 0;
    for (int i = 0; i < handSize; i++) {
        char card = hand[i];
        if (card >= '2' && card <= '9') {
            score += card - '0';
        } else if (card == '10' || card == 'J' || card == 'Q' || card == 'K') {
            score += 10;
        } else if (card == 'A') {
            score += 11;
        }
    }
    return score;
}

// Function to print the player's hand
void printPlayerHand() {
    printf("Your hand: ");
    for (int i = 0; i < handSize; i++) {
        printf("%c ", hand[i]);
    }
    printf("\n");
}

// Function to print the dealer's hand
void printDealerHand() {
    printf("Dealer's hand: ");
    for (int i = 0; i < dealerSize; i++) {
        printf("%c ", dealer[i]);
    }
    printf("\n");
}

// Function to check if the player has busted
int playerBust() {
    return playerScore > 21;
}

// Function to check if the dealer has busted
int dealerBust() {
    return dealerScore > 21;
}

// Function to check if the player has won
int playerWin() {
    return playerScore > dealerScore && !playerBust();
}

// Function to check if the dealer has won
int dealerWin() {
    return dealerScore > playerScore && !dealerBust();
}

// Function to check if the game is a tie
int tie() {
    return playerScore == dealerScore;
}

// Function to play the game
void playGame() {
    // Shuffle the deck
    shuffleDeck();

    // Deal two cards to the player and two cards to the dealer
    addCardToHand(dealCard());
    addCardToHand(dealCard());
    addCardToDealer(dealCard());
    addCardToDealer(dealCard());

    // Calculate the player's and dealer's scores
    playerScore = calculateScore(hand);
    dealerScore = calculateScore(dealer);

    // Print the player's and dealer's hands
    printPlayerHand();
    printDealerHand();

    // Get the player's next move
    char move;
    do {
        printf("Hit (h) or stand (s)? ");
        scanf(" %c", &move);
    } while (move != 'h' && move != 's');

    // If the player hits, deal another card to the player
    if (move == 'h') {
        addCardToHand(dealCard());
        playerScore = calculateScore(hand);
        printPlayerHand();
    }

    // If the player stands, the dealer's turn begins
    if (move == 's') {
        while (dealerScore < 17) {
            addCardToDealer(dealCard());
            dealerScore = calculateScore(dealer);
            printDealerHand();
        }
    }

    // Check the game state
    if (playerBust()) {
        state = PLAYER_BUST;
    } else if (dealerBust()) {
        state = DEALER_BUST;
    } else if (playerWin()) {
        state = PLAYER_WIN;
    } else if (dealerWin()) {
        state = DEALER_WIN;
    } else if (tie()) {
        state = TIE;
    }

    // Print the game result
    switch (state) {
        case PLAYING:
            printf("The game is still playing.\n");
            break;
        case PLAYER_BUST:
            printf("You bust! The dealer wins.\n");
            break;
        case DEALER_BUST:
            printf("The dealer busts! You win.\n");
            break;
        case PLAYER_WIN:
            printf("You win!\n");
            break;
        case DEALER_WIN:
            printf("The dealer wins.\n");
            break;
        case TIE:
            printf("Tie!\n");
            break;
    }
}

// Main function
int main() {
    // Play the game
    playGame();

    return 0;
}