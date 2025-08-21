//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LEN 30

typedef struct {
    char name[NAME_LEN];
    float price;
    int quantity;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} Portfolio;

void init_portfolio(Portfolio *p) {
    p->count = 0;
}

void add_stock(Portfolio *p, const char *name, float price, int quantity) {
    if (p->count < MAX_STOCKS) {
        strncpy(p->stocks[p->count].name, name, NAME_LEN);
        p->stocks[p->count].price = price;
        p->stocks[p->count].quantity = quantity;
        p->count++;
    } else {
        printf("Portfolio full. Cannot add more stocks.\n");
    }
}

void display_portfolio(const Portfolio *p) {
    printf("Current Portfolio:\n");
    for (int i = 0; i < p->count; i++) {
        printf("Stock: %s | Price: %.2f | Quantity: %d\n",
                p->stocks[i].name, p->stocks[i].price, p->stocks[i].quantity);
    }
}

float calculate_total_value(const Portfolio *p) {
    float total = 0.0;
    for (int i = 0; i < p->count; i++) {
        total += p->stocks[i].price * p->stocks[i].quantity;
    }
    return total;
}

void update_stock_price(Portfolio *p, const char *name, float new_price) {
    for (int i = 0; i < p->count; i++) {
        if (strcmp(p->stocks[i].name, name) == 0) {
            p->stocks[i].price = new_price;
            printf("Updated price of %s to %.2f\n", name, new_price);
            return;
        }
    }
    printf("Stock %s not found in portfolio.\n", name);
}

void random_price_fluctuation(Portfolio *p) {
    srand(time(NULL));
    for (int i = 0; i < p->count; i++) {
        float fluctuation = ((rand() % 200 - 100) / 100.0); // Random fluctuation between -1 and 1
        p->stocks[i].price += fluctuation;
        if (p->stocks[i].price < 0) {
            p->stocks[i].price = 0; // Prevent negative prices
        }
    }
}

int main() {
    Portfolio portfolio;
    init_portfolio(&portfolio);
    
    add_stock(&portfolio, "Apple", 150.00, 10);
    add_stock(&portfolio, "Google", 2800.00, 5);
    add_stock(&portfolio, "Amazon", 3400.00, 2);
    
    display_portfolio(&portfolio);
    
    printf("Total portfolio value: %.2f\n", calculate_total_value(&portfolio));
    
    update_stock_price(&portfolio, "Apple", 155.75);
    update_stock_price(&portfolio, "Tesla", 750.00); // Stock not found case

    printf("\nFluctuating prices...\n");
    random_price_fluctuation(&portfolio);
    
    display_portfolio(&portfolio);
    
    printf("Total portfolio value after fluctuation: %.2f\n", calculate_total_value(&portfolio));
    
    return 0;
}