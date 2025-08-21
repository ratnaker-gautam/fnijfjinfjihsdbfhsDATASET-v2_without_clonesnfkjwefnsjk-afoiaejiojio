//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
int top_card = 0;

void initialize_deck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }
}

void shuffle_deck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int rand_index = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[rand_index];
        deck[rand_index] = temp;
    }
}

Card draw_card() {
    if (top_card >= DECK_SIZE) {
        fprintf(stderr, "No more cards in the deck.\n");
        exit(1);
    }
    return deck[top_card++];
}

void deal_hands(Player *p1, Player *p2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        p1->hand[i] = draw_card();
        p2->hand[i] = draw_card();
    }
}

void print_hand(Player player, const char *name) {
    printf("%s's hand:\n", name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", ranks[player.hand[i].rank], suits[player.hand[i].suit]);
    }
}

int evaluate_hand(Player player) {
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        score += player.hand[i].rank + 2; // Adding 2 because the lowest rank is 2
    }
    return score;
}

void determine_winner(Player p1, Player p2) {
    int score1 = evaluate_hand(p1);
    int score2 = evaluate_hand(p2);
    
    printf("\nScore: Player 1: %d | Player 2: %d\n", score1, score2);
    if (score1 > score2) {
        printf("Player 1 wins!\n");
    } else if (score2 > score1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    initialize_deck();
    shuffle_deck();

    Player player1, player2;
    
    deal_hands(&player1, &player2);

    print_hand(player1, "Player 1");
    print_hand(player2, "Player 2");

    determine_winner(player1, player2);

    return 0;
}