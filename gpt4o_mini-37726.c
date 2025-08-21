//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define PLAYER_COUNT 2
#define MAX_NAME_LEN 20

typedef struct {
    char *name;
    int score;
    int hand[HAND_SIZE];
} Player;

typedef struct {
    int cards[DECK_SIZE];
    int top;
} Deck;

void initialize_deck(Deck *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck->cards[i] = i;
    }
    deck->top = DECK_SIZE - 1;
}

void shuffle_deck(Deck *deck) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        int temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

int draw_card(Deck *deck) {
    if (deck->top < 0) {
        fprintf(stderr, "No more cards in the deck\n");
        exit(EXIT_FAILURE);
    }
    return deck->cards[deck->top--];
}

void initialize_players(Player players[]) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        players[i].name = (char *)malloc(MAX_NAME_LEN);
        printf("Enter name for Player %d: ", i + 1);
        scanf("%s", players[i].name);
        players[i].score = 0;
    }
}

void deal_cards(Player players[], Deck *deck) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = draw_card(deck);
        }
    }
}

void display_hand(Player *player) {
    printf("%s's Hand: ", player->name);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%d ", player->hand[i]);
    }
    printf("\n");
}

void free_players(Player players[]) {
    for (int i = 0; i < PLAYER_COUNT; i++) {
        free(players[i].name);
    }
}

int main() {
    Player players[PLAYER_COUNT];
    Deck deck;
    initialize_deck(&deck);
    shuffle_deck(&deck);
    
    initialize_players(players);
    
    deal_cards(players, &deck);
    
    for (int i = 0; i < PLAYER_COUNT; i++) {
        display_hand(&players[i]);
    }
    
    // Example scoring (random score, replace with actual game rules)
    for (int i = 0; i < PLAYER_COUNT; i++) {
        players[i].score = rand() % 100; // Random score for demonstration
        printf("%s Score: %d\n", players[i].name, players[i].score);
    }
    
    // Free allocated memory
    free_players(players);
    
    return 0;
}