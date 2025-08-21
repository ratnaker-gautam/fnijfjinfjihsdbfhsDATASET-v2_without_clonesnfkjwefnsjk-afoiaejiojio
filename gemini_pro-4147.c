//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

struct stock {
  char *name;
  float price;
  float change;
};

int main() {
  // Allocate memory for the array of stocks
  struct stock *stocks[MAX_STOCKS];

  // Initialize the array of stocks
  for (int i = 0; i < MAX_STOCKS; i++) {
    stocks[i] = NULL;
  }

  // Get the number of stocks from the user
  int num_stocks;
  printf("Enter the number of stocks: ");
  scanf("%d", &num_stocks);

  // Get the data for each stock
  for (int i = 0; i < num_stocks; i++) {
    // Allocate memory for the stock
    stocks[i] = malloc(sizeof(struct stock));

    // Get the name of the stock
    char *name = malloc(100);
    printf("Enter the name of stock %d: ", i + 1);
    scanf("%s", name);

    // Get the price of the stock
    float price;
    printf("Enter the price of stock %d: ", i + 1);
    scanf("%f", &price);

    // Get the change in the price of the stock
    float change;
    printf("Enter the change in the price of stock %d: ", i + 1);
    scanf("%f", &change);

    // Store the data in the stock
    stocks[i]->name = name;
    stocks[i]->price = price;
    stocks[i]->change = change;
  }

  // Print the data for each stock
  printf("\nStock Market Tracker\n");
  printf("--------------------\n");
  for (int i = 0; i < num_stocks; i++) {
    printf("%s: $%.2f (%.2f%%)\n", stocks[i]->name, stocks[i]->price, stocks[i]->change);
  }

  // Free the memory allocated for the array of stocks
  for (int i = 0; i < MAX_STOCKS; i++) {
    if (stocks[i] != NULL) {
      free(stocks[i]->name);
      free(stocks[i]);
    }
  }

  return 0;
}