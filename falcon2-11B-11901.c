//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

// Function to shuffle the deck of cards
void shuffle(int deck[]) {
    int i, j;
    for (i = 0; i < (sizeof(deck) / sizeof(deck[0])); i++) {
        int j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal a card from the deck
int deal_card(int deck[]) {
    int card;
    card = deck[0];
    deck[0] = deck[5];
    deck[5] = card;
    return card;
}

// Function to print the hand of cards
void print_hand(int hand[]) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%d\n", hand[i]);
    }
}

// Function to calculate the value of the hand
int calculate_hand_value(int hand[]) {
    int value = 0;
    int i;
    for (i = 0; i < 5; i++) {
        int card = hand[i];
        if (card == 1) {
            value += 13;
        } else if (card == 2) {
            value += 12;
        } else if (card == 3) {
            value += 11;
        } else if (card == 4) {
            value += 10;
        } else if (card == 5) {
            value += 9;
        } else if (card == 6) {
            value += 8;
        } else if (card == 7) {
            value += 7;
        } else if (card == 8) {
            value += 6;
        } else if (card == 9) {
            value += 5;
        } else if (card == 10) {
            value += 4;
        } else if (card == 11) {
            value += 3;
        } else if (card == 12) {
            value += 2;
        } else if (card == 13) {
            value += 1;
        }
    }
    return value;
}

// Function to compare the hands
int compare_hands(int hand1[], int hand2[]) {
    int value1 = calculate_hand_value(hand1);
    int value2 = calculate_hand_value(hand2);
    if (value1 > value2) {
        return 1;
    } else if (value1 < value2) {
        return -1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    // Create an array to hold the deck of cards
    int deck[14] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    shuffle(deck);

    // Deal the cards to the players
    int player1[5] = {deal_card(deck), deal_card(deck), deal_card(deck), deal_card(deck), deal_card(deck)};
    int player2[5] = {deal_card(deck), deal_card(deck), deal_card(deck), deal_card(deck), deal_card(deck)};

    // Print the hands of the players
    printf("Player 1: ");
    print_hand(player1);
    printf("Player 2: ");
    print_hand(player2);

    // Compare the hands
    int result = compare_hands(player1, player2);

    // Print the result
    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}