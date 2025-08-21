//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_PLAYER 5

const char* suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char* ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char* cards[CARDS_PER_PLAYER];
} Player;

void initialize_deck(char deck[][10]) {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            snprintf(deck[index], 10, "%s of %s", ranks[j], suits[i]);
            index++;
        }
    }
}

void shuffle_deck(char deck[][10]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        char temp[10];
        strcpy(temp, deck[i]);
        strcpy(deck[i], deck[r]);
        strcpy(deck[r], temp);
    }
}

void deal_cards(Player* players, char deck[][10]) {
    int index = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            players[i].cards[j] = deck[index++];
        }
    }
}

void print_player_hand(Player* player) {
    printf("Player Hand: ");
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        printf("%s", player->cards[i]);
        if (i < CARDS_PER_PLAYER - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int evaluate_hand(Player* player) {
    // Simple hand evaluation (not a real poker evaluation)
    int score = 0;
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        for (int j = 0; j < 13; j++) {
            if (strstr(player->cards[i], ranks[j]) != NULL) {
                score += j + 2; // 2 for '2', 3 for '3', ..., 14 for 'A'
                break;
            }
        }
    }
    return score;
}

void determine_winner(Player* players) {
    int highest_score = 0;
    int winner_index = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        int score = evaluate_hand(&players[i]);
        printf("Player %d Score: %d\n", i + 1, score);
        if (score > highest_score) {
            highest_score = score;
            winner_index = i;
        }
    }

    printf("Player %d wins with a score of %d!\n", winner_index + 1, highest_score);
}

int main() {
    srand(time(0)); // Seed for random number generator
    char deck[NUM_CARDS][10];
    Player players[NUM_PLAYERS];

    initialize_deck(deck);
    shuffle_deck(deck);
    deal_cards(players, deck);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        print_player_hand(&players[i]);
    }

    determine_winner(players);
    return 0;
}