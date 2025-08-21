//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_PLAYERS 10
#define MAX_LOAN_AMOUNT 1000000

typedef struct {
    char name[50];
    double loan_amount;
    double interest_rate;
    int loan_term;
    double monthly_payment;
} Player;

void init_player(Player *player) {
    strcpy(player->name, "");
    player->loan_amount = 0;
    player->interest_rate = 0;
    player->loan_term = 0;
    player->monthly_payment = 0;
}

void read_player_input(Player *player) {
    printf("Enter your name: ");
    scanf("%s", player->name);

    printf("Enter loan amount: ");
    scanf("%lf", &player->loan_amount);

    printf("Enter interest rate: ");
    scanf("%lf", &player->interest_rate);

    printf("Enter loan term (in years): ");
    scanf("%d", &player->loan_term);

    player->monthly_payment = (player->loan_amount * player->interest_rate) /
                            (12 * (1 - pow(1 + player->interest_rate, -player->loan_term * 12)));
}

void print_player_info(Player player) {
    printf("Name: %s\n", player.name);
    printf("Loan amount: $%.2lf\n", player.loan_amount);
    printf("Interest rate: %.2lf%%\n", player.interest_rate * 100);
    printf("Loan term: %d years\n", player.loan_term);
    printf("Monthly payment: $%.2lf\n", player.monthly_payment);
}

int main() {
    int num_players;
    Player players[MAX_PLAYERS];

    printf("Welcome to the multiplayer mortgage calculator!\n");
    printf("How many players will be using the calculator? ");
    scanf("%d", &num_players);

    printf("Enter player information:\n");

    for (int i = 0; i < num_players; i++) {
        init_player(&players[i]);
        read_player_input(&players[i]);
        print_player_info(players[i]);
    }

    return 0;
}