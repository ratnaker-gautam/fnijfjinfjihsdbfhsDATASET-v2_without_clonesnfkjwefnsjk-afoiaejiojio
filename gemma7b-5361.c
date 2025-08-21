//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_STOCK_NUM 10
#define UPDATE_INTERVAL 5

typedef struct Stock {
    char name[20];
    double current_price;
    double previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple", 140.25, 135.23, 3.89},
    {"Microsoft", 250.12, 248.01, 0.89},
    {"Amazon", 122.00, 118.99, 2.61},
    {"Tesla", 823.41, 812.34, 1.43},
    {"Netflix", 67.89, 65.21, 4.28},
    {"Alphabet", 182.00, 178.02, 2.11},
    {"Intel", 102.63, 100.00, 2.63},
    {"IBM", 156.22, 152.88, 2.26},
    {"Oracle", 188.00, 186.01, 1.09},
    {"Johnson & Johnson", 162.25, 160.00, 1.45}
};

void update_stock_prices() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 10 + 100.0;
        stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
    }
}

int main() {

    while (1) {
        update_stock_prices();

        printf("------------------------------------------------------------------------\n");
        printf("Stock Market Tracker\n");
        printf("------------------------------------------------------------------------\n");

        for (int i = 0; i < MAX_STOCK_NUM; i++) {
            printf("%-20s: %.2lf (%.2lf%%)\n", stocks[i].name, stocks[i].current_price, stocks[i].change_percentage);
        }

        printf("\n");
        printf("Press any key to continue...");
        getchar();
        system("clear");
    }
}