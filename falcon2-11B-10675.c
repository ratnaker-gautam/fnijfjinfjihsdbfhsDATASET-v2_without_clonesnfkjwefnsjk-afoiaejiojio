//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store stock information
typedef struct {
    char name[50];
    int price;
    int quantity;
} Stock;

// Define a function to add a new stock to the tracker
void add_stock(Stock *tracker, char *name, int price, int quantity) {
    tracker->name[0] = '\0';
    strncpy(tracker->name, name, sizeof(tracker->name));
    tracker->price = price;
    tracker->quantity = quantity;
}

// Define a function to remove a stock from the tracker
void remove_stock(Stock *tracker, char *name) {
    int i;
    for (i = 0; i < sizeof(tracker) / sizeof(tracker[0]); i++) {
        if (strcmp(tracker[i].name, name) == 0) {
            strncpy(tracker[i].name, "", sizeof(tracker[i].name));
            tracker[i].price = 0;
            tracker[i].quantity = 0;
            return;
        }
    }
}

// Define a function to update the price of a stock
void update_price(Stock *tracker, char *name, int price) {
    int i;
    for (i = 0; i < sizeof(tracker) / sizeof(tracker[0]); i++) {
        if (strcmp(tracker[i].name, name) == 0) {
            tracker[i].price = price;
            return;
        }
    }
}

// Define a function to update the quantity of a stock
void update_quantity(Stock *tracker, char *name, int quantity) {
    int i;
    for (i = 0; i < sizeof(tracker) / sizeof(tracker[0]); i++) {
        if (strcmp(tracker[i].name, name) == 0) {
            tracker[i].quantity = quantity;
            return;
        }
    }
}

// Define a function to print the stock tracker
void print_tracker(Stock tracker[], int size) {
    int i;
    printf("Stock Tracker:\n");
    for (i = 0; i < size; i++) {
        printf("%s - %d - %d\n", tracker[i].name, tracker[i].price, tracker[i].quantity);
    }
}

// Define a function to calculate the total value of a stock portfolio
float calculate_portfolio_value(Stock tracker[], int size) {
    float total_value = 0.0;
    int i;
    for (i = 0; i < size; i++) {
        total_value += (tracker[i].price * tracker[i].quantity);
    }
    return total_value;
}

// Define a function to calculate the total value of a single stock
float calculate_single_stock_value(Stock stock, int quantity) {
    return (stock.price * quantity);
}

// Define a function to sell a stock from the tracker
void sell_stock(Stock *tracker, char *name, int quantity) {
    int i;
    for (i = 0; i < sizeof(tracker) / sizeof(tracker[0]); i++) {
        if (strcmp(tracker[i].name, name) == 0) {
            if (tracker[i].quantity >= quantity) {
                tracker[i].quantity -= quantity;
                printf("Sold %d shares of %s at %d each for a total of $%0.2f\n", quantity, name, tracker[i].price, calculate_single_stock_value(tracker[i], quantity));
            } else {
                printf("Only %d shares of %s are available for sale\n", tracker[i].quantity, name);
            }
            return;
        }
    }
}

// Define a function to buy a stock from the tracker
void buy_stock(Stock *tracker, char *name, int quantity) {
    int i;
    for (i = 0; i < sizeof(tracker) / sizeof(tracker[0]); i++) {
        if (strcmp(tracker[i].name, name) == 0) {
            if (tracker[i].quantity >= quantity) {
                tracker[i].quantity -= quantity;
                printf("Bought %d shares of %s at %d each for a total of $%0.2f\n", quantity, name, tracker[i].price, calculate_single_stock_value(tracker[i], quantity));
            } else {
                printf("Only %d shares of %s are available for sale\n", tracker[i].quantity, name);
            }
            return;
        }
    }
}

int main() {
    Stock tracker[10];
    char name[50];
    int price, quantity;
    int i;

    // Add some stocks to the tracker
    add_stock(tracker, "Apple", 200, 100);
    add_stock(tracker, "Microsoft", 500, 150);
    add_stock(tracker, "Tesla", 800, 250);

    // Print the stock tracker
    print_tracker(tracker, 3);

    // Update the price of a stock
    update_price(tracker, "Microsoft", 600);

    // Print the updated stock tracker
    print_tracker(tracker, 3);

    // Update the quantity of a stock
    update_quantity(tracker, "Tesla", 300);

    // Print the updated stock tracker
    print_tracker(tracker, 3);

    // Remove a stock from the tracker
    remove_stock(tracker, "Apple");

    // Print the updated stock tracker
    print_tracker(tracker, 2);

    // Calculate the total value of the stock portfolio
    float portfolio_value = calculate_portfolio_value(tracker, 2);
    printf("Total value of the stock portfolio: $%0.2f\n", portfolio_value);

    // Sell some shares of a stock
    sell_stock(tracker, "Tesla", 100);

    // Print the updated stock tracker
    print_tracker(tracker, 2);

    // Buy some shares of a stock
    buy_stock(tracker, "Microsoft", 50);

    // Print the updated stock tracker
    print_tracker(tracker, 2);

    return 0;
}