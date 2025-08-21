//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Card{
    char suit;
    int value;
}Card;

typedef struct Hand{
    Card cards[5];
    int score;
}Hand;

void print_hand(Hand hand) {
    printf("Hand: ");
    for (int i = 0; i < 5; i++) {
        printf("%d of %c\n", hand.cards[i].value, hand.cards[i].suit);
    }
    printf("\n");
}

void deal_hand(Hand* hand) {
    hand->score = 0;
    for (int i = 0; i < 5; i++) {
        hand->cards[i].value = (int) rand() % 13 + 1;
        hand->cards[i].suit = (char) (rand() % 4 + 'A');
    }
}

int get_score(Card card) {
    switch (card.suit) {
        case 'C':
        case 'D':
        case 'H':
            switch (card.value) {
                case 1:
                case 11:
                    return 4;
                case 2:
                case 12:
                    return 3;
                case 3:
                case 13:
                    return 2;
                case 4:
                case 14:
                    return 1;
            }
            break;
        case 'S':
            switch (card.value) {
                case 5:
                case 10:
                    return 4;
                case 6:
                case 11:
                    return 3;
                case 7:
                case 12:
                    return 2;
                case 8:
                case 13:
                    return 1;
            }
            break;
    }
    return 0;
}

int main() {
    Hand player_hand;
    deal_hand(&player_hand);
    print_hand(player_hand);
    int score = 0;
    for (int i = 0; i < 5; i++) {
        score += get_score(player_hand.cards[i]);
    }
    printf("Player score: %d\n", score);
    return 0;
}