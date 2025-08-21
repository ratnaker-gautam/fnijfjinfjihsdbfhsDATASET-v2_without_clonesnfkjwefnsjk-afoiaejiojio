//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 4

int main() {
    char players[MAX_PLAYERS][20];
    int num_players;
    int i;

    printf("Enter the number of players (up to %d): ", MAX_PLAYERS);
    scanf("%d", &num_players);

    for (i = 0; i < num_players; i++) {
        printf("Enter player %d's name: ", i+1);
        scanf("%s", players[i]);
    }

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Number of players: %d\n", num_players);
    printf("Players:\n");
    for (i = 0; i < num_players; i++) {
        printf("%s\n", players[i]);
    }

    int choice;
    char input[50];
    float mortgage_amount, interest_rate, term, monthly_payment;

    do {
        printf("Enter 1 to calculate mortgage\n");
        printf("Enter 2 to exit\n");
        scanf("%s", input);

        choice = atoi(input);

        if (choice == 1) {
            printf("Enter mortgage amount: ");
            scanf("%f", &mortgage_amount);

            printf("Enter interest rate (as a decimal): ");
            scanf("%f", &interest_rate);

            printf("Enter term (in years): ");
            scanf("%f", &term);

            monthly_payment = mortgage_amount * (interest_rate / 1200) * (pow(1 + (interest_rate / 1200), term)) / (pow(1 + (interest_rate / 1200), term) - 1);

            printf("Monthly payment: $%.2f\n", monthly_payment);
        }
    } while (choice!= 2);

    return 0;
}