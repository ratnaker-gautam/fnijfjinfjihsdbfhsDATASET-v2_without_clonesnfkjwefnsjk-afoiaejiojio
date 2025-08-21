//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
    int position;
} Card;

Card cards[100];
int nCards = 100;

void init_cards(void) {
    srand(time(NULL));
    for (int i = 0; i < nCards; i++) {
        int random_number = rand() % nCards;
        Card card = {random_number, i};
        cards[i] = card;
    }
}

int main(void) {
    init_cards();
    int player_turns = 0;
    int player_guesses = 0;
    int player_wins = 0;

    printf("Welcome to the C Memory Game!\n");
    printf("There are %d cards in play.\n", nCards);

    while (player_turns < 10) {
        printf("Player, it is your turn. Please guess a card.\n");
        int player_guess = 0;
        while (player_guess < 0 || player_guess > nCards) {
            printf("Please enter a number between 0 and %d:\n", nCards);
            scanf("%d", &player_guess);
        }

        int found = 0;
        for (int i = 0; i < nCards; i++) {
            if (cards[i].number == player_guess) {
                printf("You found a match! You win!\n");
                player_wins++;
            } else {
                printf("Sorry, that's not a match. Try again.\n");
            }
            found = 1;
        }

        if (!found) {
            printf("Sorry, you didn't find a match. Try again.\n");
            player_turns++;
        }
    }

    printf("Game over! You won %d times out of %d turns.\n", player_wins, player_turns);
    return 0;
}