//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char symbol[5];
    float current_price;
    float previous_closing_price;
    float change_percentage;
} Stock;

void print_stock(Stock stock) {
    printf("\n%s: \n", stock.symbol);
    printf("Current Price: $%.2f\n", stock.current_price);
    printf("Previous Closing Price: $%.2f\n", stock.previous_closing_price);
    printf("Change Percentage: %.2f%%\n", stock.change_percentage);
}

int main() {
    srand(time(NULL));

    Stock apple = {"AAPL", 137.56, 135.23, 2.17};
    Stock amazon = {"AMZN", 3085.56, 3023.21, 3.12};
    Stock microsoft = {"MSFT", 237.45, 233.12, 2.53};
    Stock facebook = {"FB", 297.65, 288.78, 3.71};

    printf("-----------------------------------------------------\n");
    printf("| SHOCKED STOCK MARKET TRACKER                       |\n");
    printf("|                                                   |\n");
    printf("-----------------------------------------------------\n");
    printf("|                                                   |\n");

    float random_move = rand() % 10 + 1;
    apple.current_price += apple.current_price * (random_move / 100.0);
    printf("Apple (%s) shocking news: \n", apple.symbol);
    print_stock(apple);

    random_move = rand() % 15 + 1;
    amazon.current_price += amazon.current_price * (random_move / 100.0);
    printf("Amazon (%s) shocking news: \n", amazon.symbol);
    print_stock(amazon);

    random_move = rand() % 5 + 1;
    microsoft.current_price += microsoft.current_price * (random_move / 100.0);
    printf("Microsoft (%s) shocking news: \n", microsoft.symbol);
    print_stock(microsoft);

    random_move = rand() % 20 + 1;
    facebook.current_price += facebook.current_price * (random_move / 100.0);
    printf("Facebook (%s) shocking news: \n", facebook.symbol);
    print_stock(facebook);

    printf("-----------------------------------------------------\n");

    return 0;
}