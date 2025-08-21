//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a node in the blockchain
typedef struct node {
  char *data;
  struct node *next;
} node_t;

// Define the blockchain
typedef struct blockchain {
  node_t *head;
  node_t *tail;
} blockchain_t;

// Create a new blockchain
blockchain_t *create_blockchain() {
  blockchain_t *blockchain = malloc(sizeof(blockchain_t));
  blockchain->head = NULL;
  blockchain->tail = NULL;
  return blockchain;
}

// Add a new node to the blockchain
void add_node(blockchain_t *blockchain, char *data) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->data = malloc(strlen(data) + 1);
  strcpy(new_node->data, data);
  new_node->next = NULL;

  if (blockchain->head == NULL) {
    blockchain->head = new_node;
    blockchain->tail = new_node;
  } else {
    blockchain->tail->next = new_node;
    blockchain->tail = new_node;
  }
}

// Print the blockchain
void print_blockchain(blockchain_t *blockchain) {
  node_t *current_node = blockchain->head;
  while (current_node != NULL) {
    printf("%s\n", current_node->data);
    current_node = current_node->next;
  }
}

// Free the blockchain
void free_blockchain(blockchain_t *blockchain) {
  node_t *current_node = blockchain->head;
  while (current_node != NULL) {
    node_t *next_node = current_node->next;
    free(current_node->data);
    free(current_node);
    current_node = next_node;
  }
  free(blockchain);
}

// Get the current time
char *get_current_time() {
  time_t current_time = time(NULL);
  struct tm *time_info = localtime(&current_time);
  char *time_string = malloc(20);
  strftime(time_string, 20, "%Y-%m-%d %H:%M:%S", time_info);
  return time_string;
}

// Create a new stock transaction
char *create_stock_transaction(char *symbol, double price, int quantity) {
  char *transaction_string = malloc(100);
  sprintf(transaction_string, "%s,%.2f,%d", symbol, price, quantity);
  return transaction_string;
}

// Add a new stock transaction to the blockchain
void add_stock_transaction(blockchain_t *blockchain, char *symbol, double price, int quantity) {
  char *transaction_string = create_stock_transaction(symbol, price, quantity);
  char *timestamp = get_current_time();
  char *data = malloc(strlen(transaction_string) + strlen(timestamp) + 2);
  sprintf(data, "%s %s", timestamp, transaction_string);
  free(transaction_string);
  free(timestamp);
  add_node(blockchain, data);
}

// Get the current stock price for a given symbol
double get_current_stock_price(blockchain_t *blockchain, char *symbol) {
  double current_price = 0.0;
  node_t *current_node = blockchain->head;
  while (current_node != NULL) {
    char *data = current_node->data;
    char *symbol_in_data = strtok(data, ",");
    if (strcmp(symbol_in_data, symbol) == 0) {
      char *price_in_data = strtok(NULL, ",");
      current_price = atof(price_in_data);
      break;
    }
    current_node = current_node->next;
  }
  return current_price;
}

// Main function
int main() {
  // Create a new blockchain
  blockchain_t *blockchain = create_blockchain();

  // Add some stock transactions to the blockchain
  add_stock_transaction(blockchain, "AAPL", 100.00, 10);
  add_stock_transaction(blockchain, "GOOG", 120.00, 15);
  add_stock_transaction(blockchain, "AMZN", 150.00, 20);

  // Print the blockchain
  printf("Blockchain:\n");
  print_blockchain(blockchain);

  // Get the current stock price for AAPL
  double aapl_price = get_current_stock_price(blockchain, "AAPL");
  printf("Current AAPL price: %.2f\n", aapl_price);

  // Free the blockchain
  free_blockchain(blockchain);

  return 0;
}