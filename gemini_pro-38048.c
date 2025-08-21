//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STOCK_COUNT 10
#define MAX_LEN 1024

typedef struct stock {
  char name[MAX_LEN];
  double price;
  double change;
  double percent_change;
} stock_t;

int main() {
  // Initialize the stock market
  stock_t stocks[STOCK_COUNT] = {
    {"Apple", 100.00, 1.00, 1.00},
    {"Amazon", 200.00, 2.00, 1.00},
    {"Alphabet", 300.00, 3.00, 1.00},
    {"Microsoft", 400.00, 4.00, 1.00},
    {"Tesla", 500.00, 5.00, 1.00},
    {"Meta", 600.00, 6.00, 1.00},
    {"Berkshire Hathaway", 700.00, 7.00, 1.00},
    {"Visa", 800.00, 8.00, 1.00},
    {"Mastercard", 900.00, 9.00, 1.00},
    {"JPMorgan Chase", 1000.00, 10.00, 1.00}
  };

  // Get user input
  char input[MAX_LEN];
  printf("Enter a stock name or 'quit' to exit: ");
  fgets(input, MAX_LEN, stdin);

  // Loop until the user enters 'quit'
  while (strcmp(input, "quit\n") != 0) {
    // Find the stock in the list
    int found = 0;
    for (int i = 0; i < STOCK_COUNT; i++) {
      if (strcmp(input, stocks[i].name) == 0) {
        found = 1;

        // Print the stock information
        printf("\nStock name: %s\n", stocks[i].name);
        printf("Stock price: $%.2f\n", stocks[i].price);
        printf("Stock change: $%.2f\n", stocks[i].change);
        printf("Stock percent change: %.2f%%\n", stocks[i].percent_change);
        break;
      }
    }

    // If the stock was not found, print an error message
   if(!found) printf("Stock not found.\n");
    printf("\nEnter a stock name or 'quit' to exit: ");
    fgets(input, MAX_LEN, stdin);
  }

  return 0;
}