//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of players and expenses
#define MAX_PLAYERS 10
#define MAX_EXPENSES 100

// Define the structure of a player
typedef struct {
    char name[20];
    int balance;
    int num_expenses;
    int expenses[MAX_EXPENSES];
} Player;

// Define the structure of an expense
typedef struct {
    char description[50];
    int amount;
    int payer;
    int participants[MAX_PLAYERS];
} Expense;

// Create an array of players
Player players[MAX_PLAYERS];

// Create an array of expenses
Expense expenses[MAX_EXPENSES];

// Initialize the players
void initialize_players() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].balance = 0;
        players[i].num_expenses = 0;
    }
}

// Initialize the expenses
void initialize_expenses() {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        strcpy(expenses[i].description, "");
        expenses[i].amount = 0;
        expenses[i].payer = -1;
        for (int j = 0; j < MAX_PLAYERS; j++) {
            expenses[i].participants[j] = 0;
        }
    }
}

// Add a player
void add_player(char *name) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (strcmp(players[i].name, "") == 0) {
            strcpy(players[i].name, name);
            players[i].balance = 0;
            players[i].num_expenses = 0;
            break;
        }
    }
}

// Add an expense
void add_expense(char *description, int amount, int payer, int *participants, int num_participants) {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        if (strcmp(expenses[i].description, "") == 0) {
            strcpy(expenses[i].description, description);
            expenses[i].amount = amount;
            expenses[i].payer = payer;
            for (int j = 0; j < num_participants; j++) {
                expenses[i].participants[participants[j]] = 1;
            }
            break;
        }
    }
}

// Calculate the balance of each player
void calculate_balances() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].balance = 0;
    }
    for (int i = 0; i < MAX_EXPENSES; i++) {
        int num_participants = 0;
        for (int j = 0; j < MAX_PLAYERS; j++) {
            if (expenses[i].participants[j] == 1) {
                num_participants++;
            }
        }
        int share = expenses[i].amount / num_participants;
        players[expenses[i].payer].balance -= share * (num_participants - 1);
        for (int j = 0; j < MAX_PLAYERS; j++) {
            if (expenses[i].participants[j] == 1 && j != expenses[i].payer) {
                players[j].balance += share;
            }
        }
    }
}

// Print the balances of all players
void print_balances() {
    printf("Balances:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (strcmp(players[i].name, "") != 0) {
            printf("%s: %d\n", players[i].name, players[i].balance);
        }
    }
}

// Main function
int main() {
    // Initialize the players and expenses
    initialize_players();
    initialize_expenses();

    // Add some players
    add_player("Alice");
    add_player("Bob");
    add_player("Carol");

    // Add some expenses
    int participants1[] = {0, 1};
    add_expense("Dinner", 20, 0, participants1, 2);
    int participants2[] = {0, 1, 2};
    add_expense("Movie", 30, 1, participants2, 3);

    // Calculate the balances of all players
    calculate_balances();

    // Print the balances of all players
    print_balances();

    return 0;
}