//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the stock market
#define NUM_STOCKS 10
#define MAX_PRICE 100
#define MIN_PRICE 10

// Define the player
#define STARTING_CASH 1000
#define MAX_STOCKS_OWNED 5

// Create a random stock market
void create_stock_market(int* prices) {
    for (int i = 0; i < NUM_STOCKS; i++) {
        prices[i] = rand() % (MAX_PRICE - MIN_PRICE) + MIN_PRICE;
    }
}

// Print the stock market
void print_stock_market(int* prices) {
    printf("Stock Market:\n");
    for (int i = 0; i < NUM_STOCKS; i++) {
        printf("Stock %d: $%d\n", i + 1, prices[i]);
    }
}

// Create a player
void create_player(int* cash, int* stocks_owned) {
    *cash = STARTING_CASH;
    for (int i = 0; i < MAX_STOCKS_OWNED; i++) {
        stocks_owned[i] = 0;
    }
}

// Print the player's portfolio
void print_portfolio(int cash, int* stocks_owned) {
    printf("Portfolio:\n");
    printf("Cash: $%d\n", cash);
    for (int i = 0; i < MAX_STOCKS_OWNED; i++) {
        if (stocks_owned[i] > 0) {
            printf("Stock %d: %d shares\n", i + 1, stocks_owned[i]);
        }
    }
}

// Buy a stock
void buy_stock(int* cash, int* stocks_owned, int stock, int num_shares) {
    if (num_shares <= 0) {
        printf("Error: Invalid number of shares\n");
        return;
    }
    if (stock < 1 || stock > NUM_STOCKS) {
        printf("Error: Invalid stock number\n");
        return;
    }
    int price = rand() % (MAX_PRICE - MIN_PRICE) + MIN_PRICE;
    int cost = price * num_shares;
    if (cost > *cash) {
        printf("Error: Not enough cash\n");
        return;
    }
    *cash -= cost;
    stocks_owned[stock - 1] += num_shares;
}

// Sell a stock
void sell_stock(int* cash, int* stocks_owned, int stock, int num_shares) {
    if (num_shares <= 0) {
        printf("Error: Invalid number of shares\n");
        return;
    }
    if (stock < 1 || stock > NUM_STOCKS) {
        printf("Error: Invalid stock number\n");
        return;
    }
    int price = rand() % (MAX_PRICE - MIN_PRICE) + MIN_PRICE;
    int value = price * num_shares;
    if (stocks_owned[stock - 1] < num_shares) {
        printf("Error: Not enough shares\n");
        return;
    }
    *cash += value;
    stocks_owned[stock - 1] -= num_shares;
}

// Play the game
void play_game() {
    // Create the stock market
    int prices[NUM_STOCKS];
    create_stock_market(prices);

    // Create the player
    int cash;
    int stocks_owned[MAX_STOCKS_OWNED];
    create_player(&cash, stocks_owned);

    // Print the initial state of the game
    print_stock_market(prices);
    print_portfolio(cash, stocks_owned);

    // Get the player's input
    int choice;
    int stock;
    int num_shares;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Buy a stock\n");
        printf("2. Sell a stock\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the stock number: ");
                scanf("%d", &stock);
                printf("Enter the number of shares: ");
                scanf("%d", &num_shares);
                buy_stock(&cash, stocks_owned, stock, num_shares);
                break;
            case 2:
                printf("Enter the stock number: ");
                scanf("%d", &stock);
                printf("Enter the number of shares: ");
                scanf("%d", &num_shares);
                sell_stock(&cash, stocks_owned, stock, num_shares);
                break;
            case 3:
                return;
            default:
                printf("Error: Invalid choice\n");
        }

        // Print the updated state of the game
        print_stock_market(prices);
        print_portfolio(cash, stocks_owned);
    }
}

// Main function
int main() {
    srand(time(NULL));
    play_game();
    return 0;
}