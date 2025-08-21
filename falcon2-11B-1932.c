//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int user_cards[5], computer_cards[5];
    int user_score = 0, computer_score = 0;

    // Deal cards to both players
    for (int i = 0; i < 5; i++) {
        user_cards[i] = rand() % 13 + 1;
        computer_cards[i] = rand() % 13 + 1;
    }

    // Print the cards to the screen
    printf("Your cards: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", user_cards[i]);
    }

    printf("\nComputer's cards: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", computer_cards[i]);
    }

    // Play the game
    while (user_score < 5 && computer_score < 5) {
        // Show the cards to the screen
        printf("\nYour cards: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", user_cards[i]);
        }

        printf("\nComputer's cards: ");
        for (int i = 0; i < 5; i++) {
            printf("%d ", computer_cards[i]);
        }

        // User's turn
        printf("\nIt's your turn! Please choose one of the following options:\n");
        printf("1. Keep the cards\n");
        printf("2. Swap one card\n");
        printf("3. Swap two cards\n");

        int user_choice = 0;
        scanf("%d", &user_choice);

        if (user_choice == 1) {
            user_score++;
            printf("You kept your cards. Your score is now %d.\n", user_score);
        } else if (user_choice == 2) {
            int card_to_swap = 0;
            scanf("%d", &card_to_swap);

            if (user_cards[card_to_swap] == 1) {
                user_score++;
                printf("You swapped a card. Your score is now %d.\n", user_score);
            } else {
                printf("You cannot swap that card. Your score remains %d.\n", user_score);
            }
        } else if (user_choice == 3) {
            int card_1_to_swap = 0;
            int card_2_to_swap = 0;
            scanf("%d %d", &card_1_to_swap, &card_2_to_swap);

            if (user_cards[card_1_to_swap] == 1 && user_cards[card_2_to_swap] == 1) {
                user_score++;
                printf("You swapped two cards. Your score is now %d.\n", user_score);
            } else {
                printf("You cannot swap those cards. Your score remains %d.\n", user_score);
            }
        }

        // Computer's turn
        printf("\nNow it's the computer's turn. Please wait...\n");
        int computer_choice = 0;
        srand(time(NULL));
        computer_choice = rand() % 3;

        switch (computer_choice) {
            case 0:
                computer_score++;
                printf("The computer kept its cards. Its score is now %d.\n", computer_score);
                break;
            case 1:
                int card_to_swap = 0;
                scanf("%d", &card_to_swap);

                if (computer_cards[card_to_swap] == 1) {
                    computer_score++;
                    printf("The computer swapped a card. Its score is now %d.\n", computer_score);
                } else {
                    printf("The computer cannot swap that card. Its score remains %d.\n", computer_score);
                }
                break;
            case 2:
                int card_1_to_swap = 0;
                int card_2_to_swap = 0;
                scanf("%d %d", &card_1_to_swap, &card_2_to_swap);

                if (computer_cards[card_1_to_swap] == 1 && computer_cards[card_2_to_swap] == 1) {
                    computer_score++;
                    printf("The computer swapped two cards. Its score is now %d.\n", computer_score);
                } else {
                    printf("The computer cannot swap those cards. Its score remains %d.\n", computer_score);
                }
                break;
        }

        // Check if the game is over
        if (user_score == 5) {
            printf("Congratulations! You won the game!\n");
            break;
        } else if (computer_score == 5) {
            printf("Sorry, you lost the game.\n");
            break;
        }
    }

    return 0;
}