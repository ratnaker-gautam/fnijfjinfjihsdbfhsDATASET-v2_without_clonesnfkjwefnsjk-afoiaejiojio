//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int account_number;
  char *name;
  double balance;
} account_t;

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of 10 accounts
  account_t accounts[10];

  // Initialize the accounts with random data
  for (int i = 0; i < 10; i++) {
    accounts[i].account_number = rand();
    accounts[i].name = malloc(10);
    sprintf(accounts[i].name, "Account %d", i);
    accounts[i].balance = rand() / 1000.0;
  }

  // Print the initial state of the accounts
  printf("Initial state of the accounts:\n");
  for (int i = 0; i < 10; i++) {
    printf("Account %d: %s, %.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
  }

  // Perform a series of surreal transactions
  for (int i = 0; i < 10; i++) {
    // Select two random accounts
    int account1 = rand() % 10;
    int account2 = rand() % 10;

    // Perform a random transaction
    double amount = rand() / 1000.0;
    if (rand() % 2 == 0) {
      // Transfer money from account1 to account2
      accounts[account1].balance -= amount;
      accounts[account2].balance += amount;
    } else {
      // Transfer money from account2 to account1
      accounts[account2].balance -= amount;
      accounts[account1].balance += amount;
    }
  }

  // Print the final state of the accounts
  printf("\nFinal state of the accounts:\n");
  for (int i = 0; i < 10; i++) {
    printf("Account %d: %s, %.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
  }

  // Free the memory allocated for the account names
  for (int i = 0; i < 10; i++) {
    free(accounts[i].name);
  }

  return 0;
}