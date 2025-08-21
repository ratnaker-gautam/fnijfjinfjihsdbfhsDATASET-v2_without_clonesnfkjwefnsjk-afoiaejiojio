//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LEN 20

typedef struct Stock {
  char name[MAX_STOCK_NAME_LEN];
  double price;
  double previous_price;
  double change;
  double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
  {"Apple Inc.", 140.25, 142.00, -1.75, -1.23},
  {"Microsoft Corp.", 250.00, 252.50, -2.50, -1.00},
  {"Amazon Inc.", 125.50, 128.00, -2.50, -2.00},
  {"Tesla Inc.", 90.00, 92.00, -2.00, -2.22},
  {"Ford Motor Company", 18.25, 18.50, -0.25, -1.36},
  {"General Motors Company", 23.00, 23.25, -0.25, -1.09},
  {"Volkswagen AG", 15.75, 16.00, -0.25, -1.56},
  {"Toyota Motor Corporation", 12.00, 12.25, -0.25, -2.00},
  {"Honda Motor Company", 10.50, 10.75, -0.25, -2.00},
  {"Nissan Motor Company", 9.00, 9.25, -0.25, -2.78}
};

void update_stock_prices() {
  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    stocks[i].previous_price = stocks[i].price;
    stocks[i].price = rand() % 10 + 100.00;
    stocks[i].change = stocks[i].price - stocks[i].previous_price;
    stocks[i].change_percentage = (stocks[i].change / stocks[i].previous_price) * 100.00;
  }
}

void display_stock_summary() {
  printf("------------------------------------------------------------------------\n");
  printf("Stock Summary\n");
  printf("------------------------------------------------------------------------\n");
  printf("Name\t\tPrice\t\tPrevious Price\t\tChange\t\tChange Percentage\n");
  printf("------------------------------------------------------------------------\n");
  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    printf("%s\t\t%.2lf\t\t%.2lf\t\t%.2lf\t\t%.2lf%\n", stocks[i].name, stocks[i].price, stocks[i].previous_price, stocks[i].change, stocks[i].change_percentage);
  }
  printf("------------------------------------------------------------------------\n");
}

int main() {
  update_stock_prices();
  display_stock_summary();

  sleep(1);

  update_stock_prices();
  display_stock_summary();

  return 0;
}