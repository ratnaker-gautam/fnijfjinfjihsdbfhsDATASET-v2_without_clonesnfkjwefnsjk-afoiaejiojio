//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int account_number;
  char *name;
  double balance;
} account;

int main() {
  account accounts[] = {
    {12345, "Alice", 1000.0},
    {23456, "Bob", 2000.0},
    {34567, "Carol", 3000.0}
  };

  int num_accounts = sizeof(accounts) / sizeof(account);

  while (1) {
    int account_number;
    printf("Enter account number: ");
    scanf("%d", &account_number);

    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
      if (accounts[i].account_number == account_number) {
        index = i;
        break;
      }
    }

    if (index == -1) {
      printf("Account not found.\n");
    } else {
      int choice;
      printf("1. Deposit\n2. Withdraw\n3. Balance\n4. Quit\n");
      scanf("%d", &choice);

      switch (choice) {
        case 1:
          double amount;
          printf("Enter amount to deposit: ");
          scanf("%lf", &amount);
          accounts[index].balance += amount;
          printf("New balance: %.2lf\n", accounts[index].balance);
          break;
        case 2:
          printf("Enter amount to withdraw: ");
          scanf("%lf", &amount);
          if (amount > accounts[index].balance) {
            printf("Insufficient funds.\n");
          } else {
            accounts[index].balance -= amount;
            printf("New balance: %.2lf\n", accounts[index].balance);
          }
          break;
        case 3:
          printf("Balance: %.2lf\n", accounts[index].balance);
          break;
        case 4:
          exit(0);
        default:
          printf("Invalid choice.\n");
      }
    }
  }

  return 0;
}