//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRATITUDE_LEVELS 5
#define GRATITUDE_CARDS 20

typedef struct gratitude_card {
    char message[50];
    int level;
} gratitude_card_t;

void init_gratitude_cards(gratitude_card_t *cards) {
    int i;
    for (i = 0; i < GRATITUDE_CARDS; i++) {
        sprintf(cards[i].message, "Level %d: %s", i + 1,
                            "I am grateful for the sunshine on my face.");
        cards[i].level = i + 1;
    }
}

void shuffle_gratitude_cards(gratitude_card_t *cards) {
    int i, j, temp;
    for (i = 0; i < GRATITUDE_CARDS; i++) {
        for (j = i + 1; j < GRATITUDE_CARDS; j++) {
            temp = cards[i].level;
            cards[i].level = cards[j].level;
            cards[j].level = temp;
        }
    }
}

void display_gratitude_card(gratitude_card_t *cards, int index) {
    printf("Level %d: %s\n", cards[index].level, cards[index].message);
}

int main() {
    srand(time(NULL));

    gratitude_card_t cards[GRATITUDE_CARDS];
    init_gratitude_cards(cards);
    shuffle_gratitude_cards(cards);

    int current_level = 1;
    int correct_answers = 0;

    while (current_level <= GRATITUDE_LEVELS) {
        display_gratitude_card(cards, rand() % GRATITUDE_CARDS);

        printf("What is the message on the card? ");
        char user_input[50];
        fgets(user_input, 50, stdin);

        if (strcmp(user_input, cards[rand() % GRATITUDE_CARDS].message) == 0) {
            correct_answers++;
            printf("Correct! The message on the card is: %s\n",
                   cards[rand() % GRATITUDE_CARDS].message);
        } else {
            printf("Incorrect. The message on the card is: %s\n",
                   cards[rand() % GRATITUDE_CARDS].message);
        }

        if (current_level == GRATITUDE_LEVELS) {
            printf("You got %d out of %d correct.\n", correct_answers,
                   GRATITUDE_LEVELS * GRATITUDE_CARDS);
            break;
        }

        current_level++;
    }

    return 0;
}