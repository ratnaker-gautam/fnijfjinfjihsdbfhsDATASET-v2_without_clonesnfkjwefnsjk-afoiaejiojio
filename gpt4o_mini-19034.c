//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

const char* suit_names[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char* rank_names[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int num_cards;
} Player;

void initialize_deck(Card deck[]) {
    int index = 0;
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int rand_index = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[rand_index];
        deck[rand_index] = temp;
    }
}

void deal_hand(Card deck[], Player* player, int* deck_index) {
    player->num_cards = HAND_SIZE;
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[*deck_index];
        (*deck_index)++;
    }
}

void print_hand(Player* player) {
    for (int i = 0; i < player->num_cards; i++) {
        printf("%s of %s\n", rank_names[player->hand[i].rank], suit_names[player->hand[i].suit]);
    }
}

void hold_cards(Player* player, int hold[]) {
    Player new_hand = {{0}, 0};
    printf("Select cards to hold (1-5):\n");
    for (int i = 0; i < player->num_cards; i++) {
        printf("Hold card %d (y/n)? ", i + 1);
        char response;
        scanf(" %c", &response);
        if (response == 'y' || response == 'Y') {
            new_hand.hand[new_hand.num_cards++] = player->hand[i];
        }
    }
    player->num_cards = new_hand.num_cards;
    for (int i = 0; i < new_hand.num_cards; i++) {
        player->hand[i] = new_hand.hand[i];
    }
}

void replace_discarded_cards(Card deck[], Player* player, int* deck_index) {
    for (int i = player->num_cards; i < HAND_SIZE; i++) {
        player->hand[i] = deck[*deck_index];
        (*deck_index)++;
    }
    player->num_cards = HAND_SIZE;
}

void evaluate_hand(Player* player) {
    // This implementation just prints the hand currently
    // A full poker hand evaluation algorithm would go here
    printf("Final hand:\n");
    print_hand(player);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Card deck[DECK_SIZE];
    Player player, computer;
    int deck_index = 0;

    initialize_deck(deck);
    shuffle_deck(deck);
    
    deal_hand(deck, &player, &deck_index);
    deal_hand(deck, &computer, &deck_index);

    printf("Your initial hand:\n");
    print_hand(&player);

    // Player chooses which cards to hold
    hold_cards(&player, (int[]){0, 0, 0, 0, 0});

    // Replace discarded cards from the deck
    replace_discarded_cards(deck, &player, &deck_index);
    
    // Evaluate the final poker hand
    evaluate_hand(&player);
    
    printf("\nComputer's Final hand:\n");
    evaluate_hand(&computer);

    return 0;
}