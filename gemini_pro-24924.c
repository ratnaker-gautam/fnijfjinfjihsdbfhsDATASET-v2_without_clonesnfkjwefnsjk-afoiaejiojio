//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Customer Types
typedef enum {
  CUSTOMER_REGULAR,
  CUSTOMER_PREMIUM,
  CUSTOMER_CORPORATE
} customer_type;

// Account Types
typedef enum {
  ACCOUNT_SAVINGS,
  ACCOUNT_CHECKING,
  ACCOUNT_LOAN
} account_type;

// Transaction Types
typedef enum {
  TRANSACTION_DEPOSIT,
  TRANSACTION_WITHDRAWAL,
  TRANSACTION_TRANSFER
} transaction_type;

// Customer Data Structure
typedef struct {
  int customer_id;
  char customer_name[50];
  customer_type customer_type;
} customer;

// Account Data Structure
typedef struct {
  int account_number;
  account_type account_type;
  double balance;
  int customer_id;
} account;

// Transaction Data Structure
typedef struct {
  int transaction_id;
  transaction_type transaction_type;
  double amount;
  int account_number;
} transaction;

// Sample Customers
customer customers[] = {
  {1, "John Doe", CUSTOMER_REGULAR},
  {2, "Jane Smith", CUSTOMER_PREMIUM},
  {3, "Acme Corp", CUSTOMER_CORPORATE}
};

// Sample Accounts
account accounts[] = {
  {1001, ACCOUNT_SAVINGS, 1000.0, 1},
  {1002, ACCOUNT_CHECKING, 2000.0, 2},
  {1003, ACCOUNT_LOAN, 3000.0, 3}
};

// Sample Transactions
transaction transactions[] = {
  {1, TRANSACTION_DEPOSIT, 500.0, 1001},
  {2, TRANSACTION_WITHDRAWAL, 200.0, 1002},
  {3, TRANSACTION_TRANSFER, 100.0, 1001, 1002}
};

// Function to display a customer's information
void display_customer_info(customer customer) {
  printf("Customer ID: %d\n", customer.customer_id);
  printf("Customer Name: %s\n", customer.customer_name);

  switch (customer.customer_type) {
    case CUSTOMER_REGULAR:
      printf("Customer Type: Regular\n");
      break;
    case CUSTOMER_PREMIUM:
      printf("Customer Type: Premium\n");
      break;
    case CUSTOMER_CORPORATE:
      printf("Customer Type: Corporate\n");
      break;
  }
}

// Function to display an account's information
void display_account_info(account account) {
  printf("Account Number: %d\n", account.account_number);

  switch (account.account_type) {
    case ACCOUNT_SAVINGS:
      printf("Account Type: Savings\n");
      break;
    case ACCOUNT_CHECKING:
      printf("Account Type: Checking\n");
      break;
    case ACCOUNT_LOAN:
      printf("Account Type: Loan\n");
      break;
  }

  printf("Balance: %.2f\n", account.balance);
  printf("Customer ID: %d\n", account.customer_id);
}

// Function to display a transaction's information
void display_transaction_info(transaction transaction) {
  printf("Transaction ID: %d\n", transaction.transaction_id);

  switch (transaction.transaction_type) {
    case TRANSACTION_DEPOSIT:
      printf("Transaction Type: Deposit\n");
      break;
    case TRANSACTION_WITHDRAWAL:
      printf("Transaction Type: Withdrawal\n");
      break;
    case TRANSACTION_TRANSFER:
      printf("Transaction Type: Transfer\n");
      break;
  }

  printf("Amount: %.2f\n", transaction.amount);
  printf("Account Number: %d\n", transaction.account_number);
}

// Main Function
int main() {
  // Display Customer Information
  printf("Customer Information:\n");
  for (int i = 0; i < 3; i++) {
    display_customer_info(customers[i]);
    printf("\n");
  }

  // Display Account Information
  printf("Account Information:\n");
  for (int i = 0; i < 3; i++) {
    display_account_info(accounts[i]);
    printf("\n");
  }

  // Display Transaction Information
  printf("Transaction Information:\n");
  for (int i = 0; i < 3; i++) {
    display_transaction_info(transactions[i]);
    printf("\n");
  }

  return 0;
}