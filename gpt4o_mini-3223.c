//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYERS 10

typedef struct {
    char name[50];
    double principal;
    double annualInterestRate;
    int years;
} Player;

void calculateMonthlyPayment(double principal, double annualInterestRate, int years);
void displayPlayersPayments(Player players[], int count);

int main() {
    Player players[MAX_PLAYERS];
    int playerCount = 0;
    char morePlayers;

    // Input player details
    do {
        if (playerCount >= MAX_PLAYERS) {
            printf("Maximum number of players reached.\n");
            break;
        }
        
        // Input player's name
        printf("Enter the name of player %d: ", playerCount + 1);
        scanf("%s", players[playerCount].name);
        
        // Input mortgage details
        printf("Enter the principal amount for %s: ", players[playerCount].name);
        scanf("%lf", &players[playerCount].principal);
        printf("Enter the annual interest rate (in %%): ");
        scanf("%lf", &players[playerCount].annualInterestRate);
        printf("Enter the number of years for the loan: ");
        scanf("%d", &players[playerCount].years);
        
        playerCount++;
        
        printf("Do you want to add another player? (y/n): ");
        scanf(" %c", &morePlayers);
    } while (morePlayers == 'y' || morePlayers == 'Y');

    // Display all players' payments
    displayPlayersPayments(players, playerCount);
    
    return 0;
}

void calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment;

    if (monthlyInterestRate != 0) {
        monthlyPayment = (principal * monthlyInterestRate) 
                         / (1 - (1 / pow(1 + monthlyInterestRate, numberOfPayments)));
    } else {
        monthlyPayment = principal / numberOfPayments;
    }

    printf("Monthly Payment: %.2lf\n", monthlyPayment);
}

void displayPlayersPayments(Player players[], int count) {
    printf("\n------- Mortgage Payments -------\n");
    for (int i = 0; i < count; i++) {
        printf("\nPlayer: %s\n", players[i].name);
        printf("Principal Amount: %.2lf\n", players[i].principal);
        printf("Annual Interest Rate: %.2lf%%\n", players[i].annualInterestRate);
        printf("Loan Duration: %d years\n", players[i].years);
        
        calculateMonthlyPayment(players[i].principal, players[i].annualInterestRate, players[i].years);
    }
    printf("\n--------------------------------\n");
}