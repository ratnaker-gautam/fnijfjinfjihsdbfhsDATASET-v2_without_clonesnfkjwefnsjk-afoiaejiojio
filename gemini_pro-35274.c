//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME 20
#define MAX_PRICE 1000000

typedef struct {
  char name[MAX_STOCK_NAME];
  int price;
  int change;
} Stock;

int main() {
  srand(time(NULL));

  // Create an array of stocks
  Stock stocks[MAX_STOCKS];

  // Initialize the stocks with random data
  for (int i = 0; i < MAX_STOCKS; i++) {
    // Generate a random name
    char name[MAX_STOCK_NAME];
    for (int j = 0; j < MAX_STOCK_NAME; j++) {
      name[j] = 'A' + rand() % 26;
    }
    name[MAX_STOCK_NAME - 1] = '\0';
    strcpy(stocks[i].name, name);

    // Generate a random price
    stocks[i].price = rand() % MAX_PRICE;

    // Generate a random change
    stocks[i].change = rand() % 100 - 50;
  }

  // Print the header
  printf("Wasteland Stock Market Tracker\n");
  printf("-----------------------------\n");
  printf("Name\tPrice\tChange\n");

  // Print the stocks
  for (int i = 0; i < MAX_STOCKS; i++) {
    printf("%s\t%d\t%d\n", stocks[i].name, stocks[i].price, stocks[i].change);
  }

  return 0;
}