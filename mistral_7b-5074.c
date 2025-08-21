//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Medieval Structure for Personal Finance
typedef struct {
    char name[50];
    int goldCoins;
    int silverCoins;
    int copperCoins;
} KnightlyAccount;

// Function to initialize account
void initAccount(KnightlyAccount *account, const char *name) {
    strcpy(account->name, name);
    account->goldCoins = 0;
    account->silverCoins = 0;
    account->copperCoins = 0;
}

// Function to add gold coins
void addGoldCoins(KnightlyAccount *account, int gold) {
    account->goldCoins += gold;
}

// Function to add silver coins
void addSilverCoins(KnightlyAccount *account, int silver) {
    account->silverCoins += silver;
}

// Function to add copper coins
void addCopperCoins(KnightlyAccount *account, int copper) {
    account->copperCoins += copper;
}

// Function to display account balance
void displayBalance(const KnightlyAccount *account) {
    printf("Name: %s\n", account->name);
    printf("Gold Coins: %d\n", account->goldCoins);
    printf("Silver Coins: %d\n", account->silverCoins);
    printf("Copper Coins: %d\n", account->copperCoins);
}

int main() {
    KnightlyAccount knight;

    // Initialize knight's account
    initAccount(&knight, "Sir Lancelot");

    // Add gold coins
    addGoldCoins(&knight, 100);

    // Add silver coins
    addSilverCoins(&knight, 50);

    // Add copper coins
    addCopperCoins(&knight, 200);

    // Display account balance
    displayBalance(&knight);

    return 0;
}