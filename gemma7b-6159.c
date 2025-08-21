//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LEN 20

typedef struct Stock {
  char name[MAX_STOCK_NAME_LEN];
  double price;
  double change;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
  {"Apple", 150.0, 2.5},
  {"Microsoft", 220.0, -1.2},
  {"Amazon", 120.0, 0.8},
  {"Tesla", 300.0, 0.4},
  {"Google", 180.0, 1.1},
  {"Intel", 130.0, -0.6},
  {"Johnson & Johnson", 280.0, 1.6},
  {"Ford Motor Company", 160.0, -0.2},
  {"General Motors", 140.0, 0.1},
  {"Boeing", 240.0, -0.5}
};

int main() {

  int i, j;
  time_t t;

  t = time(NULL);

  for (i = 0; i < MAX_STOCK_NUM; i++) {
    stocks[i].change = rand() % 5 - 2;
  }

  printf("Stock Market Tracker\n");
  printf("-------------------\n");

  for (i = 0; i < MAX_STOCK_NUM; i++) {
    printf("%s: %.2lf (%.2lf)\n", stocks[i].name, stocks[i].price, stocks[i].change);
  }

  printf("\nTime: %.2lf seconds\n", t);

  return 0;
}