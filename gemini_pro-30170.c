//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 10

// Define the structure of a stock
typedef struct stock {
  char symbol[10];  // The stock symbol (e.g., "AAPL")
  double price;     // The current price of the stock
  double change;    // The change in the stock price from the previous day
} stock_t;

// Define the structure of the stock market tracker
typedef struct stock_market_tracker {
  stock_t stocks[MAX_STOCKS];  // The array of stocks being tracked
  int num_stocks;              // The number of stocks being tracked
} stock_market_tracker_t;

// Create a new stock market tracker
stock_market_tracker_t *stock_market_tracker_create() {
  stock_market_tracker_t *tracker =
      (stock_market_tracker_t *)malloc(sizeof(stock_market_tracker_t));
  if (tracker == NULL) {
    return NULL;
  }

  tracker->num_stocks = 0;

  return tracker;
}

// Destroy a stock market tracker
void stock_market_tracker_destroy(stock_market_tracker_t *tracker) {
  if (tracker == NULL) {
    return;
  }

  free(tracker);
}

// Add a stock to the tracker
int stock_market_tracker_add_stock(stock_market_tracker_t *tracker,
                                   const char *symbol, double price,
                                   double change) {
  if (tracker == NULL || symbol == NULL) {
    return -1;
  }

  if (tracker->num_stocks >= MAX_STOCKS) {
    return -1;
  }

  strcpy(tracker->stocks[tracker->num_stocks].symbol, symbol);
  tracker->stocks[tracker->num_stocks].price = price;
  tracker->stocks[tracker->num_stocks].change = change;
  tracker->num_stocks++;

  return 0;
}

// Remove a stock from the tracker
int stock_market_tracker_remove_stock(stock_market_tracker_t *tracker,
                                    const char *symbol) {
  if (tracker == NULL || symbol == NULL) {
    return -1;
  }

  for (int i = 0; i < tracker->num_stocks; i++) {
    if (strcmp(tracker->stocks[i].symbol, symbol) == 0) {
      for (int j = i + 1; j < tracker->num_stocks; j++) {
        tracker->stocks[j - 1] = tracker->stocks[j];
      }
      tracker->num_stocks--;
      return 0;
    }
  }

  return -1;
}

// Get the stock price for a given symbol
double stock_market_tracker_get_stock_price(stock_market_tracker_t *tracker,
                                           const char *symbol) {
  if (tracker == NULL || symbol == NULL) {
    return -1.0;
  }

  for (int i = 0; i < tracker->num_stocks; i++) {
    if (strcmp(tracker->stocks[i].symbol, symbol) == 0) {
      return tracker->stocks[i].price;
    }
  }

  return -1.0;
}

// Get the stock change for a given symbol
double stock_market_tracker_get_stock_change(stock_market_tracker_t *tracker,
                                            const char *symbol) {
  if (tracker == NULL || symbol == NULL) {
    return -1.0;
  }

  for (int i = 0; i < tracker->num_stocks; i++) {
    if (strcmp(tracker->stocks[i].symbol, symbol) == 0) {
      return tracker->stocks[i].change;
    }
  }

  return -1.0;
}

// Print the stock market tracker
void stock_market_tracker_print(stock_market_tracker_t *tracker) {
  if (tracker == NULL) {
    return;
  }

  printf("Stock Market Tracker\n");
  printf("--------------------\n");
  for (int i = 0; i < tracker->num_stocks; i++) {
    printf("%s %.2f %.2f\n", tracker->stocks[i].symbol, tracker->stocks[i].price,
           tracker->stocks[i].change);
  }
  printf("\n");
}

int main() {
  // Create a new stock market tracker
  stock_market_tracker_t *tracker = stock_market_tracker_create();

  // Add some stocks to the tracker
  stock_market_tracker_add_stock(tracker, "AAPL", 150.00, 1.00);
  stock_market_tracker_add_stock(tracker, "GOOG", 1200.00, 2.00);
  stock_market_tracker_add_stock(tracker, "AMZN", 3000.00, 3.00);

  // Print the stock market tracker
  stock_market_tracker_print(tracker);

  // Get the stock price for AAPL
  double aapl_price = stock_market_tracker_get_stock_price(tracker, "AAPL");
  printf("AAPL price: %.2f\n", aapl_price);

  // Get the stock change for GOOG
  double goog_change = stock_market_tracker_get_stock_change(tracker, "GOOG");
  printf("GOOG change: %.2f\n", goog_change);

  // Remove AMZN from the tracker
  stock_market_tracker_remove_stock(tracker, "AMZN");

  // Print the stock market tracker again
  stock_market_tracker_print(tracker);

  // Destroy the stock market tracker
  stock_market_tracker_destroy(tracker);

  return 0;
}