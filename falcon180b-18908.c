//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_LOAN_AMOUNT 1000000
#define MAX_LOAN_TERM 30
#define INTEREST_RATE 0.05

typedef struct {
    char name[20];
    int loan_amount;
    int loan_term;
} Player;

void initialize_player(Player *player) {
    strcpy(player->name, "");
    player->loan_amount = 0;
    player->loan_term = 0;
}

int main() {
    int num_players;
    int i;
    Player players[MAX_PLAYERS];

    printf("Enter number of players: ");
    scanf("%d", &num_players);

    for (i = 0; i < num_players; i++) {
        printf("Enter name of player %d: ", i + 1);
        scanf("%s", players[i].name);
    }

    int loan_amount, loan_term;
    double monthly_payment, total_interest, total_payment;

    printf("\nEnter loan amount: ");
    scanf("%d", &loan_amount);

    printf("Enter loan term in years: ");
    scanf("%d", &loan_term);

    if (loan_amount > MAX_LOAN_AMOUNT || loan_term > MAX_LOAN_TERM) {
        printf("Invalid loan amount or term.\n");
        return 1;
    }

    monthly_payment = (double)loan_amount * INTEREST_RATE * pow(1 + INTEREST_RATE, loan_term) / (pow(1 + INTEREST_RATE, loan_term) - 1);
    total_interest = monthly_payment * loan_term - loan_amount;
    total_payment = monthly_payment * loan_term;

    printf("\nMonthly payment: $%.2f\n", monthly_payment);
    printf("Total interest: $%.2f\n", total_interest);
    printf("Total payment: $%.2f\n", total_payment);

    return 0;
}