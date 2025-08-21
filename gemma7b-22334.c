//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LEN 20

typedef struct Stock {
  char name[MAX_STOCK_NAME_LEN];
  double current_price;
  double previous_price;
  double change;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
  {"Apple", 149.23, 150.12, -0.89},
  {"Microsoft", 268.41, 269.21, -0.80},
  {"Amazon", 123.44, 123.86, -0.42},
  {"Tesla", 862.12, 863.24, -1.12},
  {"Netflix", 568.21, 568.89, -0.68},
  {"Google", 1823.44, 1824.12, -0.68},
  {"Intel", 115.34, 115.88, -0.54},
  {"IBM", 146.21, 146.88, -0.67},
  {"Oracle", 128.64, 128.88, -0.24},
  {"Sony", 834.23, 834.54, -0.31}
};

void update_stocks() {
  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    stocks[i].previous_price = stocks[i].current_price;
    stocks[i].current_price = rand() % 100 + 100.0;
    stocks[i].change = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
  }
}

void display_stocks() {
  system("clear");
  printf("---------------------------------------------------------\n");
  printf("Stock Market Simulator\n");
  printf("---------------------------------------------------------\n");
  printf("Stock Name\t\tCurrent Price\t\tPrevious Price\t\tChange\n");
  printf("---------------------------------------------------------\n");
  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    printf("%s\t\t%.2lf\t\t%.2lf\t\t%.2lf%\n", stocks[i].name, stocks[i].current_price, stocks[i].previous_price, stocks[i].change);
  }
  printf("---------------------------------------------------------\n");
}

int main() {
  update_stocks();
  display_stocks();

  time_t now = time(NULL);
  sleep(now % 60) + 1;

  update_stocks();
  display_stocks();

  return 0;
}