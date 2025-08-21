//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 3
#define COL 4
#define NUM_CARDS (ROW * COL)
#define MAX_TRIES 3

typedef struct {
    int row;
    int col;
    char face_up;
    char card_value;
} Card;

void init_deck(Card deck[NUM_CARDS]) {
    for(int i=0; i<NUM_CARDS; i++) {
        deck[i].row = i / ROW;
        deck[i].col = i % ROW;
        deck[i].face_up = 0;
        deck[i].card_value = 'A' + (i % 13);
    }
}

void print_deck(Card deck[NUM_CARDS]) {
    for(int i=0; i<NUM_CARDS; i++) {
        if(deck[i].face_up) {
            printf("%c ", deck[i].card_value);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

void flip_card(Card deck[NUM_CARDS], int card_num) {
    deck[card_num].face_up =!deck[card_num].face_up;
}

int check_match(Card deck[NUM_CARDS], int card1_num, int card2_num) {
    if(deck[card1_num].face_up && deck[card2_num].face_up) {
        if(deck[card1_num].card_value == deck[card2_num].card_value) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    init_deck(deck);
    int tries = 0;
    while(tries < MAX_TRIES) {
        print_deck(deck);
        int card1_num, card2_num;
        scanf("%d %d", &card1_num, &card2_num);
        if(card1_num >= 0 && card1_num < NUM_CARDS && card2_num >= 0 && card2_num < NUM_CARDS) {
            if(check_match(deck, card1_num, card2_num)) {
                flip_card(deck, card1_num);
                flip_card(deck, card2_num);
            } else {
                flip_card(deck, card1_num);
                flip_card(deck, card2_num);
                tries++;
            }
        } else {
            printf("Invalid input\n");
        }
    }
    if(tries == MAX_TRIES) {
        printf("You lose\n");
    } else {
        printf("You win\n");
    }
    return 0;
}