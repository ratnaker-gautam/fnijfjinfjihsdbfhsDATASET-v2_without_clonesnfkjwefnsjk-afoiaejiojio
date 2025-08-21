//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

typedef struct {
  int account_number;
  char *name;
  double balance;
} bank_account;

bank_account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void create_account(int account_number, char *name, double balance) {
  if (num_accounts >= MAX_ACCOUNTS) {
    printf("Error: Too many accounts!\n");
    return;
  }

  accounts[num_accounts].account_number = account_number;
  accounts[num_accounts].name = strdup(name);
  accounts[num_accounts].balance = balance;

  num_accounts++;
}

void deposit(int account_number, double amount) {
  int i;

  for (i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance += amount;
      return;
    }
  }

  printf("Error: Account not found!\n");
}

void withdraw(int account_number, double amount) {
  int i;

  for (i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      if (accounts[i].balance >= amount) {
        accounts[i].balance -= amount;
        return;
      } else {
        printf("Error: Insufficient funds!\n");
        return;
      }
    }
  }

  printf("Error: Account not found!\n");
}

void print_account(int account_number) {
  int i;

  for (i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      printf("Account number: %d\n", accounts[i].account_number);
      printf("Name: %s\n", accounts[i].name);
      printf("Balance: $%.2f\n", accounts[i].balance);
      return;
    }
  }

  printf("Error: Account not found!\n");
}

int main() {
  int choice;
  int account_number;
  char name[100];
  double balance;
  double amount;

  // Create some sample accounts
  create_account(12345, "John Doe", 1000.00);
  create_account(67890, "Jane Doe", 2000.00);

  while (1) {
    printf("1. Create account\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Print account\n");
    printf("5. Quit\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        printf("Enter account number: ");
        scanf("%d", &account_number);
        printf("Enter name: ");
        scanf(" %[^\n]s", name);
        printf("Enter balance: ");
        scanf("%lf", &balance);

        create_account(account_number, name, balance);
        break;
      case 2:
        printf("Enter account number: ");
        scanf("%d", &account_number);
        printf("Enter amount to deposit: ");
        scanf("%lf", &amount);

        deposit(account_number, amount);
        break;
      case 3:
        printf("Enter account number: ");
        scanf("%d", &account_number);
        printf("Enter amount to withdraw: ");
        scanf("%lf", &amount);

        withdraw(account_number, amount);
        break;
      case 4:
        printf("Enter account number: ");
        scanf("%d", &account_number);

        print_account(account_number);
        break;
      case 5:
        printf("Goodbye!\n");
        exit(0);
      default:
        printf("Invalid choice!\n");
    }
  }

  return 0;
}