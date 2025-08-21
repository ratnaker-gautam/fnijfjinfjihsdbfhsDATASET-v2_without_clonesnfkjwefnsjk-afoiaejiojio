//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUITS 4
#define RANKS 13

typedef struct deck {
    char suits[SUITS];
    char ranks[RANKS];
    int cards[52];
} deck;

typedef struct player {
    int score;
    int remaining_cards;
    deck hand[5];
} player;

typedef struct hand {
    int score;
    int size;
} hand;

void shuffle(deck *deck) {
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        char temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal(player *player, deck *deck) {
    for (int i = 0; i < 5; i++) {
        int card = draw(deck);
        player->hand[i].cards[card] = 1;
        player->remaining_cards--;
    }
}

int draw(deck *deck) {
    int card = rand() % 52;
    if (deck->cards[card] == 0) {
        return card;
    }
    deck->cards[card] = 0;
    return -1;
}

int play(player *player1, player *player2, hand *hands, deck *deck) {
    int i = 0;
    while (player1->remaining_cards > 0 && player2->remaining_cards > 0) {
        if (player1->remaining_cards > player2->remaining_cards) {
            int card = draw(deck);
            hands[0].score += card;
            player1->remaining_cards--;
            hands[0].size++;
        } else if (player1->remaining_cards < player2->remaining_cards) {
            int card = draw(deck);
            hands[1].score += card;
            player2->remaining_cards--;
            hands[1].size++;
        } else {
            int card1 = draw(deck);
            int card2 = draw(deck);
            hands[0].score += card1;
            hands[0].size++;
            hands[1].score += card2;
            hands[1].size++;
            player1->remaining_cards--;
            player2->remaining_cards--;
        }
        i++;
    }
    return i;
}

int compare(hand *hand1, hand *hand2) {
    if (hand1->size > hand2->size) {
        return 1;
    } else if (hand1->size < hand2->size) {
        return -1;
    } else {
        if (hand1->score > hand2->score) {
            return 1;
        } else if (hand1->score < hand2->score) {
            return -1;
        } else {
            return 0;
        }
    }
}

void cleanup(deck *deck) {
    for (int i = 0; i < 52; i++) {
        deck->cards[i] = 1;
    }
}

int main() {
    deck deck;
    shuffle(&deck);
    player player1, player2;
    hand hands[2];
    player1.remaining_cards = 5;
    player2.remaining_cards = 5;
    deal(&player1, &deck);
    deal(&player2, &deck);
    play(&player1, &player2, hands, &deck);
    int i = 0;
    while (i < 2) {
        if (i == 0) {
            printf("Player 1: %d\n", hands[0].score);
        } else {
            printf("Player 2: %d\n", hands[1].score);
        }
        i++;
    }
    cleanup(&deck);
    return 0;
}