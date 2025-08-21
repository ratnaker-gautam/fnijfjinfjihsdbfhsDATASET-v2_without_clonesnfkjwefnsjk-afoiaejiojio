//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DECK_SIZE 52
#define MAX_PLAYER_COUNT 2

typedef struct card {
    int rank;
    char suit;
} card_t;

typedef struct player {
    char name[30];
    int score;
    card_t hand[5];
} player_t;

typedef struct deck {
    card_t deck[MAX_DECK_SIZE];
    int top;
} deck_t;

int compare_ranks(const card_t* a, const card_t* b) {
    if (a->rank == b->rank) {
        return a->suit - b->suit;
    }
    return a->rank - b->rank;
}

int compare_hands(const player_t* a, const player_t* b) {
    int score_a = 0, score_b = 0;
    for (int i = 0; i < 5; i++) {
        score_a += a->hand[i].rank;
        score_b += b->hand[i].rank;
    }
    if (score_a == score_b) {
        return a->name[0] - b->name[0];
    }
    return score_a - score_b;
}

void shuffle_deck(deck_t* deck) {
    int i, j;
    for (i = 0; i < MAX_DECK_SIZE - 1; i++) {
        j = rand() % (i + 1);
        card_t temp = deck->deck[i];
        deck->deck[i] = deck->deck[j];
        deck->deck[j] = temp;
    }
}

void deal_cards(deck_t* deck, player_t* players, int num_players) {
    int i, j;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < 5; j++) {
            players[i].hand[j] = deck->deck[deck->top];
            deck->top++;
        }
    }
}

void print_hand(const player_t* player) {
    int i;
    printf("Player %s's hand:\n", player->name);
    for (i = 0; i < 5; i++) {
        printf("%d of %c\n", player->hand[i].rank, player->hand[i].suit);
    }
}

int main() {
    deck_t deck;
    deck.top = 0;

    player_t player1, player2;
    strcpy(player1.name, "Player 1");
    strcpy(player2.name, "Player 2");
    player1.score = 0;
    player2.score = 0;

    deck.deck[0] = (card_t) {3,'s'};
    deck.deck[1] = (card_t) {4,'s'};
    deck.deck[2] = (card_t) {5,'s'};
    deck.deck[3] = (card_t) {6,'s'};
    deck.deck[4] = (card_t) {7,'s'};
    deck.deck[5] = (card_t) {8,'s'};
    deck.deck[6] = (card_t) {9,'s'};
    deck.deck[7] = (card_t) {10,'s'};
    deck.deck[8] = (card_t) {11,'s'};
    deck.deck[9] = (card_t) {12,'s'};
    deck.deck[10] = (card_t) {13,'s'};
    deck.deck[11] = (card_t) {14,'s'};
    deck.deck[12] = (card_t) {15,'s'};
    deck.deck[13] = (card_t) {16,'s'};
    deck.deck[14] = (card_t) {17,'s'};
    deck.deck[15] = (card_t) {18,'s'};
    deck.deck[16] = (card_t) {19,'s'};
    deck.deck[17] = (card_t) {20,'s'};
    deck.deck[18] = (card_t) {21,'s'};
    deck.deck[19] = (card_t) {22,'s'};
    deck.deck[20] = (card_t) {23,'s'};
    deck.deck[21] = (card_t) {24,'s'};
    deck.deck[22] = (card_t) {25,'s'};
    deck.deck[23] = (card_t) {26,'s'};
    deck.deck[24] = (card_t) {27,'s'};
    deck.deck[25] = (card_t) {28,'s'};
    deck.deck[26] = (card_t) {29,'s'};
    deck.deck[27] = (card_t) {30,'s'};
    deck.deck[28] = (card_t) {31,'s'};
    deck.deck[29] = (card_t) {32,'s'};
    deck.deck[30] = (card_t) {33,'s'};
    deck.deck[31] = (card_t) {34,'s'};
    deck.deck[32] = (card_t) {35,'s'};
    deck.deck[33] = (card_t) {36,'s'};
    deck.deck[34] = (card_t) {37,'s'};
    deck.deck[35] = (card_t) {38,'s'};
    deck.deck[36] = (card_t) {39,'s'};
    deck.deck[37] = (card_t) {40,'s'};
    deck.deck[38] = (card_t) {41,'s'};
    deck.deck[39] = (card_t) {42,'s'};
    deck.deck[40] = (card_t) {43,'s'};
    deck.deck[41] = (card_t) {44,'s'};
    deck.deck[42] = (card_t) {45,'s'};
    deck.deck[43] = (card_t) {46,'s'};
    deck.deck[44] = (card_t) {47,'s'};
    deck.deck[45] = (card_t) {48,'s'};
    deck.deck[46] = (card_t) {49,'s'};
    deck.deck[47] = (card_t) {50,'s'};
    deck.deck[48] = (card_t) {51,'s'};
    deck.deck[49] = (card_t) {52,'s'};

    shuffle_deck(&deck);

    deal_cards(&deck, &player1, 1);
    deal_cards(&deck, &player2, 1);

    print_hand(&player1);
    print_hand(&player2);

    return 0;
}