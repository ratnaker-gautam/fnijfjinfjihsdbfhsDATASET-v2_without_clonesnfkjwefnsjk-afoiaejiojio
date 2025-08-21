//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100

typedef struct {
  char *name;
  int balance;
  time_t last_activity;
  char *notes;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(char *name, int balance, char *notes) {
  if (num_accounts < MAX_ACCOUNTS) {
    Account *account = &accounts[num_accounts++];
    account->name = strdup(name);
    account->balance = balance;
    account->last_activity = time(NULL);
    account->notes = strdup(notes);
  } else {
    printf("Error: Maximum number of accounts reached.\n");
  }
}

void list_accounts() {
  for (int i = 0; i < num_accounts; i++) {
    Account *account = &accounts[i];
    printf("%s\t%d\t%s\n", account->name, account->balance, account->notes);
  }
}

void deposit(char *name, int amount) {
  for (int i = 0; i < num_accounts; i++) {
    Account *account = &accounts[i];
    if (strcmp(account->name, name) == 0) {
      account->balance += amount;
      account->last_activity = time(NULL);
      printf("Deposited %d into %s's account.\n", amount, name);
      return;
    }
  }
  printf("Error: Account not found.\n");
}

void withdraw(char *name, int amount) {
  for (int i = 0; i < num_accounts; i++) {
    Account *account = &accounts[i];
    if (strcmp(account->name, name) == 0) {
      if (account->balance >= amount) {
        account->balance -= amount;
        account->last_activity = time(NULL);
        printf("Withdrew %d from %s's account.\n", amount, name);
        return;
      } else {
        printf("Error: Insufficient funds.\n");
        return;
      }
    }
  }
  printf("Error: Account not found.\n");
}

void transfer(char *from_name, char *to_name, int amount) {
  for (int i = 0; i < num_accounts; i++) {
    Account *from_account = &accounts[i];
    if (strcmp(from_account->name, from_name) == 0) {
      if (from_account->balance >= amount) {
        for (int j = 0; j < num_accounts; j++) {
          Account *to_account = &accounts[j];
          if (strcmp(to_account->name, to_name) == 0) {
            from_account->balance -= amount;
            to_account->balance += amount;
            from_account->last_activity = time(NULL);
            to_account->last_activity = time(NULL);
            printf("Transferred %d from %s to %s.\n", amount, from_name, to_name);
            return;
          }
        }
        printf("Error: To account not found.\n");
        return;
      } else {
        printf("Error: Insufficient funds.\n");
        return;
      }
    }
  }
  printf("Error: From account not found.\n");
}

void print_account(char *name) {
  for (int i = 0; i < num_accounts; i++) {
    Account *account = &accounts[i];
    if (strcmp(account->name, name) == 0) {
      printf("%s\t%d\t%s\n", account->name, account->balance, account->notes);
      return;
    }
  }
  printf("Error: Account not found.\n");
}

void print_help() {
  printf("Commands:\n");
  printf("  add <name> <balance> <notes>\n");
  printf("  list\n");
  printf("  deposit <name> <amount>\n");
  printf("  withdraw <name> <amount>\n");
  printf("  transfer <from> <to> <amount>\n");
  printf("  print <name>\n");
  printf("  help\n");
  printf("  quit\n");
}

int main() {
  char input[100];
  char name[100];
  int balance;
  char notes[100];
  int amount;
  char from_name[100];
  char to_name[100];

  // Seed the random number generator
  srand(time(NULL));

  // Create some sample accounts
  add_account("John Doe", 1000, "A wealthy merchant");
  add_account("Jane Doe", 500, "A humble farmer");
  add_account("Richard Roe", 2000, "A powerful lord");
  add_account("Mary Roe", 1000, "A beautiful lady");

  // Run the main loop
  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline character

    // Parse the input
    if (sscanf(input, "add %s %d %[^\n]", name, &balance, notes) == 3) {
      add_account(name, balance, notes);
    } else if (strcmp(input, "list") == 0) {
      list_accounts();
    } else if (sscanf(input, "deposit %s %d", name, &amount) == 2) {
      deposit(name, amount);
    } else if (sscanf(input, "withdraw %s %d", name, &amount) == 2) {
      withdraw(name, amount);
    } else if (sscanf(input, "transfer %s %s %d", from_name, to_name, &amount) == 3) {
      transfer(from_name, to_name, amount);
    } else if (sscanf(input, "print %s", name) == 1) {
      print_account(name);
    } else if (strcmp(input, "help") == 0) {
      print_help();
    } else if (strcmp(input, "quit") == 0) {
      break;
    } else {
      printf("Invalid command.\n");
    }
  }

  return 0;
}