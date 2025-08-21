//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  char name[50];
  char account_number[20];
  float balance;
} Account;

typedef struct {
  int id;
  char name[50];
  Account accounts[10];
  int num_accounts;
} Customer;

typedef struct {
  int id;
  char name[50];
  Customer customers[10];
  int num_customers;
} Bank;

Bank banks[10];
int num_banks;

void create_bank(char *name) {
  int id = num_banks++;
  strcpy(banks[id].name, name);
  banks[id].id = id;
  banks[id].num_customers = 0;
}

void create_customer(Bank *bank, char *name) {
  int id = bank->num_customers++;
  strcpy(bank->customers[id].name, name);
  bank->customers[id].id = id;
  bank->customers[id].num_accounts = 0;
}

void create_account(Customer *customer, char *account_number, float balance) {
  int id = customer->num_accounts++;
  strcpy(customer->accounts[id].account_number, account_number);
  customer->accounts[id].balance = balance;
}

void deposit(Customer *customer, char *account_number, float amount) {
  for (int i = 0; i < customer->num_accounts; i++) {
    if (strcmp(customer->accounts[i].account_number, account_number) == 0) {
      customer->accounts[i].balance += amount;
      return;
    }
  }
}

void withdraw(Customer *customer, char *account_number, float amount) {
  for (int i = 0; i < customer->num_accounts; i++) {
    if (strcmp(customer->accounts[i].account_number, account_number) == 0) {
      if (customer->accounts[i].balance >= amount) {
        customer->accounts[i].balance -= amount;
      } else {
        printf("Insufficient funds\n");
      }
      return;
    }
  }
}

void transfer(Customer *from_customer, char *from_account_number,
             Customer *to_customer, char *to_account_number, float amount) {
  for (int i = 0; i < from_customer->num_accounts; i++) {
    if (strcmp(from_customer->accounts[i].account_number, from_account_number) == 0) {
      if (from_customer->accounts[i].balance >= amount) {
        from_customer->accounts[i].balance -= amount;
        for (int j = 0; j < to_customer->num_accounts; j++) {
          if (strcmp(to_customer->accounts[j].account_number, to_account_number) == 0) {
            to_customer->accounts[j].balance += amount;
            return;
          }
        }
      } else {
        printf("Insufficient funds\n");
      }
      return;
    }
  }
}

void print_customer(Customer *customer) {
  printf("Customer: %s\n", customer->name);
  for (int i = 0; i < customer->num_accounts; i++) {
    printf("  Account: %s, Balance: %.2f\n", customer->accounts[i].account_number,
           customer->accounts[i].balance);
  }
}

void print_bank(Bank *bank) {
  printf("Bank: %s\n", bank->name);
  for (int i = 0; i < bank->num_customers; i++) {
    print_customer(&bank->customers[i]);
  }
}

int main() {
  srand(time(NULL));

  create_bank("Bank of America");
  create_bank("Chase");
  create_bank("Citibank");

  create_customer(&banks[0].customers[0], "John Doe");
  create_customer(&banks[0].customers[1], "Jane Smith");
  create_customer(&banks[1].customers[0], "Michael Jones");
  create_customer(&banks[1].customers[1], "Sarah Miller");
  create_customer(&banks[2].customers[0], "David Brown");
  create_customer(&banks[2].customers[1], "Jessica Garcia");

  create_account(&banks[0].customers[0], "1234567890", 1000.00);
  create_account(&banks[0].customers[0], "0987654321", 500.00);
  create_account(&banks[0].customers[1], "1111111111", 2000.00);
  create_account(&banks[0].customers[1], "2222222222", 1000.00);
  create_account(&banks[1].customers[0], "3333333333", 3000.00);
  create_account(&banks[1].customers[0], "4444444444", 2000.00);
  create_account(&banks[1].customers[1], "5555555555", 4000.00);
  create_account(&banks[1].customers[1], "6666666666", 3000.00);
  create_account(&banks[2].customers[0], "7777777777", 5000.00);
  create_account(&banks[2].customers[0], "8888888888", 4000.00);
  create_account(&banks[2].customers[1], "9999999999", 6000.00);
  create_account(&banks[2].customers[1], "0000000000", 5000.00);

  deposit(&banks[0].customers[0], "1234567890", 100.00);
  withdraw(&banks[0].customers[0], "0987654321", 50.00);
  transfer(&banks[0].customers[0], "1234567890", &banks[1].customers[0], "3333333333", 200.00);
  transfer(&banks[1].customers[1], "6666666666", &banks[2].customers[0], "7777777777", 300.00);

  print_bank(&banks[0]);
  printf("\n");
  print_bank(&banks[1]);
  printf("\n");
  print_bank(&banks[2]);

  return 0;
}