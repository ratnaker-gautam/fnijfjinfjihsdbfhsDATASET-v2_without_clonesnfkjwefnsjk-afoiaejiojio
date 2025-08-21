//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

Card deck[NUM_CARDS];

void initialize_deck() {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *ranks[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", 
                     "Jack", "Queen", "King", "Ace"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            index++;
        }
    }
}

void shuffle_deck() {
    srand(time(0));
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void draw_hand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[i];
    }
}

void print_hand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

void romantic_message() {
    printf("As the cards are drawn, hearts flutter and eyes sparkle.\n");
    printf("In the realm of poker, love finds a way to shine brighter!\n");
}

int main() {
    Card player1_hand[HAND_SIZE];
    Card player2_hand[HAND_SIZE];
    
    printf("A romantic evening begins, where the cards tell a story...\n");
    
    initialize_deck();
    shuffle_deck();
    
    romantic_message();
    
    draw_hand(player1_hand);
    draw_hand(player2_hand);
    
    printf("\nPlayer 1, your hand:\n");
    print_hand(player1_hand);
    
    printf("\nPlayer 2, your hand:\n");
    print_hand(player2_hand);
    
    printf("\nThe night is filled with laughter and love as the cards reveal their secrets...\n");
    
    // Simple game logic to determine the winner based on the first card
    if (player1_hand[0].rank[0] > player2_hand[0].rank[0]) {
        printf("\nPlayer 1 wins with a remarkable display of passion!\n");
    } else if (player1_hand[0].rank[0] < player2_hand[0].rank[0]) {
        printf("\nPlayer 2 steals the heart with an unexpected victory!\n");
    } else {
        printf("\nIt's a tie, just like love that binds us together!\n");
    }
    
    printf("\nThis game of poker is not just about cards, but the stories they tell... (fin)\n");
    return 0;
}