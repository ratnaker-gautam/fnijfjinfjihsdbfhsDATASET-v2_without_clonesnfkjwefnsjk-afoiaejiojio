//Falcon-180B DATASET v1.0 Category: Table Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int player_score = 0, dealer_score = 0, choice, card_value;
    char play_again;
    int deck[13] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
    int *hand = malloc(sizeof(int) * 2);
    int i;

    srand(time(NULL));

    // Shuffle deck
    for (i = 0; i < 13; i++) {
        int j = rand() % 13;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Deal initial cards
    hand[0] = deck[0];
    hand[1] = deck[1];
    player_score = hand[0] + hand[1];

    printf("Welcome to the C Table Game!\n\n");
    printf("You have been dealt %d and %d for a total of %d.\n", hand[0], hand[1], player_score);
    printf("Do you want to hit or stand? ");
    scanf("%d", &choice);

    while (choice == 1) {
        card_value = deck[2];
        deck[2] = deck[13];
        deck[13] = card_value;
        hand[2] = card_value;
        player_score += card_value;

        printf("\nYou have been dealt %d for a total of %d.\n", card_value, player_score);
        printf("Do you want to hit or stand? ");
        scanf("%d", &choice);

        if (player_score > 21) {
            printf("\nBust! You lose.\n");
            break;
        }
    }

    while (deck[0]!= 13) {
        card_value = deck[0];
        deck[0] = deck[13];
        deck[13] = card_value;
        dealer_score += card_value;
    }

    printf("\nDealer's turn...\n");
    while (dealer_score < 17) {
        card_value = deck[0];
        deck[0] = deck[13];
        deck[13] = card_value;
        dealer_score += card_value;
    }

    printf("\nDealer's final score is %d.\n", dealer_score);

    if (player_score > 21 || dealer_score > 21) {
        printf("\nBoth player and dealer busted. It's a tie.\n");
    } else if (player_score > dealer_score) {
        printf("\nYou win!\n");
    } else if (dealer_score > player_score) {
        printf("\nYou lose.\n");
    } else {
        printf("\nIt's a tie.\n");
    }

    printf("\nDo you want to play again? (y/n) ");
    scanf(" %c", &play_again);

    if (play_again == 'y') {
        main();
    } else {
        printf("\nThanks for playing!\n");
    }

    return 0;
}