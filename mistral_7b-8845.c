//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function to generate a random card
int generate_card() {
    return rand() % 52;
}

// Function to print a card
void print_card(int card) {
    int suit = card / 13;
    int value = card % 13;

    printf("%c%d ", (value == 0) ? 'T' : (value > 9) ? value + 'A' - 10 : value + '0');
    printf((suit == 0) ? "S" : ((suit == 1) ? "C" : ((suit == 2) ? "D" : "H")));
}

// Function to deal a card to a player
int deal_card(int* hand, int* num_cards) {
    int card = generate_card();
    hand[*num_cards] = card;
    (*num_cards)++;
    return card;
}

// Function to calculate the value of a hand
int calculate_hand_value(int* hand, int num_cards) {
    int value = 0;
    int aces = 0;

    for (int i = 0; i < num_cards; i++) {
        switch (hand[i] % 13) {
            case 1:
            case 11:
            case 12:
            case 13:
                value += 10;
                break;
            case 0:
            case 14:
                aces++;
                value += 11;
                break;
            default:
                value += hand[i] % 13 + 1;
                break;
        }
    }

    while (aces > 0 && value <= 11) {
        value += 10;
        aces--;
    }

    return value;
}

// Function to print a hand
void print_hand(int* hand, int num_cards) {
    printf("Your hand: ");

    for (int i = 0; i < num_cards; i++) {
        print_card(hand[i]);
    }

    printf(" (Value: %d)\n", calculate_hand_value(hand, num_cards));
}

// Function to deal cards to players and compare their hands
void deal_hands() {
    int player1_hand[5];
    int player2_hand[5];
    int num_cards = 0;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            int card = deal_card(i % 2 == 0 ? player1_hand : player2_hand, &num_cards);
            printf("Dealt card %d to player %d.\n", card, i % 2 + 1);
        }
    }

    print_hand(player1_hand, num_cards);
    print_hand(player2_hand, num_cards);
}

int main() {
    srand(time(NULL));

    printf("Welcome to C Poker Game!\n");
    deal_hands();

    return 0;
}