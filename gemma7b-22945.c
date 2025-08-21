//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCK_NUM 10
#define MAX_STOCK_NAME_LEN 20

typedef struct Stock {
    char name[MAX_STOCK_NAME_LEN];
    double current_price;
    double previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
    {"Apple Inc.", 140.25, 142.00, -1.76},
    {"Microsoft Corp.", 250.50, 252.00, -0.66},
    {"Amazon Inc.", 120.00, 122.00, -1.66},
    {"Tesla Motors Inc.", 902.00, 905.00, -0.33},
    {"Oracle Corp.", 220.00, 222.00, -0.90},
    {"Intel Corp.", 110.00, 112.00, -1.81},
    {"IBM Corp.", 150.00, 152.00, -1.32},
    {"Sony Corp.", 170.00, 172.00, -1.11},
    {"Honda Motor Co.", 200.00, 202.00, -0.99},
    {"Toyota Motor Corp.", 180.00, 182.00, -1.05}
};

void update_stock_prices() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].previous_price = stocks[i].current_price;
        stocks[i].current_price = rand() % 10 + 100.00;
        stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.00;
    }
}

void print_stock_list() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: %.2f, %.2f, %.2f%\n", stocks[i].name, stocks[i].current_price, stocks[i].previous_price, stocks[i].change_percentage);
    }
}

int main() {
    update_stock_prices();
    print_stock_list();

    sleep(1);

    update_stock_prices();
    print_stock_list();

    return 0;
}