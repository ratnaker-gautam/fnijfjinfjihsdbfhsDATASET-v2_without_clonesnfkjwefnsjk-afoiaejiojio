//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    double loan_amount;
    double interest_rate;
    int loan_term;
    double monthly_payment;
} Player;

void clear_buffer() {
    while (getchar() != '\n');
}

double calculate_monthly_payment(double loan, double rate, int term) {
    double monthly_rate = rate / 100 / 12;
    int number_of_payments = term * 12;
    return (loan * monthly_rate) / (1 - pow(1 + monthly_rate, -number_of_payments));
}

void display_results(Player player) {
    printf("\nResults for %s:\n", player.name);
    printf("Loan Amount: %.2f\n", player.loan_amount);
    printf("Annual Interest Rate: %.2f%%\n", player.interest_rate);
    printf("Loan Term: %d years\n", player.loan_term);
    printf("Monthly Payment: %.2f\n", player.monthly_payment);
}

int main() {
    Player players[MAX_PLAYERS];
    int current_player = 0;
    char continue_game;

    printf("Welcome to the Multiplayer Mortgage Calculator!\n");
    
    while (1) {
        if (current_player >= MAX_PLAYERS) {
            printf("\nMax players reached. Starting the calculations!\n");
            break;
        }
        
        printf("\nPlayer %d, enter your name: ", current_player + 1);
        fgets(players[current_player].name, NAME_LENGTH, stdin);
        players[current_player].name[strcspn(players[current_player].name, "\n")] = 0; // Remove newline character

        printf("Enter the loan amount: ");
        scanf("%lf", &players[current_player].loan_amount);
        clear_buffer();

        printf("Enter the annual interest rate (%%): ");
        scanf("%lf", &players[current_player].interest_rate);
        clear_buffer();

        printf("Enter the loan term (in years): ");
        scanf("%d", &players[current_player].loan_term);
        clear_buffer();

        players[current_player].monthly_payment = calculate_monthly_payment(
            players[current_player].loan_amount,
            players[current_player].interest_rate,
            players[current_player].loan_term
        );

        display_results(players[current_player]);

        current_player++;
        printf("\nWould you like to add another player? (y/n): ");
        scanf(" %c", &continue_game);
        clear_buffer();

        if (continue_game == 'n' || continue_game == 'N') {
            break;
        }
    }

    printf("\nAll Players Results:\n");
    for (int i = 0; i < current_player; i++) {
        display_results(players[i]);
    }

    printf("\nThank you for using the Multiplayer Mortgage Calculator!\n");
    return 0;
}