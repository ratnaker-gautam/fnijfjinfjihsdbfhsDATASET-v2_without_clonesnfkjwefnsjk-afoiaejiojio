//Gemma-7B DATASET v1.0 Category: Table Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBER_OF_PILES 5
#define MAX_NUMBER_OF_CARDS_IN_A_PILE 10

typedef struct Card {
    int number;
    struct Card* next;
} Card;

typedef struct Pile {
    Card* head;
    int number_of_cards;
} Pile;

void create_pile(Pile* pile) {
    pile->head = NULL;
    pile->number_of_cards = 0;
}

void add_card_to_pile(Pile* pile, int number) {
    Card* new_card = malloc(sizeof(Card));
    new_card->number = number;
    new_card->next = NULL;

    if (pile->head == NULL) {
        pile->head = new_card;
    } else {
        pile->head->next = new_card;
    }

    pile->number_of_cards++;
}

int number_of_cards_in_pile(Pile* pile) {
    return pile->number_of_cards;
}

void shuffle_pile(Pile* pile) {
    srand(time(NULL));
    for (int i = 0; i < pile->number_of_cards; i++) {
        int random_index = rand() % pile->number_of_cards;
        Card* card = pile->head;
        for (int j = 0; j < random_index; j++) {
            card = card->next;
        }

        add_card_to_pile(pile, card->number);
        remove_card_from_pile(pile, card->number);
    }
}

void remove_card_from_pile(Pile* pile, int number) {
    Card* card = pile->head;
    Card* previous_card = NULL;

    while (card && card->number != number) {
        previous_card = card;
        card = card->next;
    }

    if (previous_card) {
        previous_card->next = card->next;
    } else {
        pile->head = card->next;
    }

    pile->number_of_cards--;
}

int main() {
    Pile* pile = malloc(sizeof(Pile));
    create_pile(pile);

    for (int i = 0; i < MAX_NUMBER_OF_PILES; i++) {
        add_card_to_pile(pile, i + 1);
    }

    shuffle_pile(pile);

    for (int i = 0; i < MAX_NUMBER_OF_PILES; i++) {
        printf("%d cards in pile %d: ", number_of_cards_in_pile(pile), i + 1);
        for (Card* card = pile->head; card; card = card->next) {
            printf("%d ", card->number);
        }
        printf("\n");
    }

    return 0;
}