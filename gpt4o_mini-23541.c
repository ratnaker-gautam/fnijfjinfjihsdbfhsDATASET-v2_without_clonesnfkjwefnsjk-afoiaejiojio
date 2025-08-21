//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define NUM_RANKS 13
#define NUM_SUITS 4

const char* suit_names[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char* rank_names[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[NUM_CARDS];
} Player;

void shuffle_deck(Card deck[], int deck_size) {
    for (int i = 0; i < deck_size; i++) {
        int j = rand() % deck_size;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_hand(Card deck[], Player* player, int* deck_index) {
    for (int i = 0; i < NUM_CARDS; i++) {
        player->hand[i] = deck[(*deck_index)++];
    }
}

void print_hand(Player* player) {
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%s of %s\n", rank_names[player->hand[i].rank], suit_names[player->hand[i].suit]);
    }
}

int evaluate_hand(Player* player) {
    int rank_count[NUM_RANKS] = {0};
    for (int i = 0; i < NUM_CARDS; i++) {
        rank_count[player->hand[i].rank]++;
    }

    for (int i = 0; i < NUM_RANKS; i++) {
        if (rank_count[i] == 4) return 7; // Four of a Kind
        if (rank_count[i] == 3) return 3; // Three of a Kind
        if (rank_count[i] == 2) return 1; // Pair
    }
    return 0; // High Card
}

void create_deck(Card deck[]) {
    int index = 0;
    for (int suit = 0; suit < NUM_SUITS; suit++) {
        for (int rank = 0; rank < NUM_RANKS; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void play_poker() {
    Card deck[NUM_RANKS * NUM_SUITS];
    create_deck(deck);
    shuffle_deck(deck, NUM_RANKS * NUM_SUITS);

    Player player, computer;
    int current_card = 0;

    deal_hand(deck, &player, &current_card);
    deal_hand(deck, &computer, &current_card);

    printf("Your hand:\n");
    print_hand(&player);

    printf("\nComputer's hand:\n");
    print_hand(&computer);

    int player_score = evaluate_hand(&player);
    int computer_score = evaluate_hand(&computer);

    printf("\nYour hand score: %d\n", player_score);
    printf("Computer's hand score: %d\n", computer_score);

    if (player_score > computer_score) {
        printf("Congratulations! You win!\n");
    } else if (player_score < computer_score) {
        printf("Computer wins! Better luck next time.\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    printf("Welcome to the Poker Game!\n");
    play_poker();
    return 0;
}