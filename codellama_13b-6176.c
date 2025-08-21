//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: authentic
// C Data Mining Example Program

#include <stdio.h>
#include <stdlib.h>

// Declare data structures
struct Customer {
  int id;
  char name[30];
  char address[50];
  char phone[15];
};

struct Transaction {
  int customer_id;
  int product_id;
  int quantity;
  float price;
};

// Declare global variables
struct Customer customers[100];
struct Transaction transactions[1000];
int num_customers = 0;
int num_transactions = 0;

// Function to read data from file
void read_data(char *filename) {
  FILE *fp;
  fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Error opening file.\n");
    exit(1);
  }
  char line[256];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Parse line
    char *token = strtok(line, ",");
    if (token == NULL) {
      continue;
    }
    // Parse customer data
    struct Customer customer;
    customer.id = atoi(token);
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    strcpy(customer.name, token);
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    strcpy(customer.address, token);
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    strcpy(customer.phone, token);
    customers[num_customers] = customer;
    num_customers++;
    // Parse transaction data
    struct Transaction transaction;
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    transaction.customer_id = atoi(token);
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    transaction.product_id = atoi(token);
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    transaction.quantity = atoi(token);
    token = strtok(NULL, ",");
    if (token == NULL) {
      continue;
    }
    transaction.price = atof(token);
    transactions[num_transactions] = transaction;
    num_transactions++;
  }
  fclose(fp);
}

// Function to print data
void print_data() {
  for (int i = 0; i < num_customers; i++) {
    printf("Customer %d: %s (%s, %s)\n", customers[i].id, customers[i].name, customers[i].address, customers[i].phone);
  }
  for (int i = 0; i < num_transactions; i++) {
    printf("Transaction %d: Customer %d, Product %d, Quantity %d, Price %.2f\n", transactions[i].customer_id, transactions[i].product_id, transactions[i].quantity, transactions[i].price);
  }
}

int main() {
  read_data("data.txt");
  print_data();
  return 0;
}