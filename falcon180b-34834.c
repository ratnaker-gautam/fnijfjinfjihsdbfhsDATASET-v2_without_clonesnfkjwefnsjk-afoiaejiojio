//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_STOCKS 10
#define MAX_THREADS 5
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(Stock* new_stock) {
    stocks[num_stocks] = *new_stock;
    num_stocks++;
}

void print_stocks() {
    printf("Current stock prices:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

void* track_stock_price(void* arg) {
    Stock* stock = (Stock*) arg;
    float new_price = stock->price;

    while (1) {
        usleep(500000); // Sleep for half a second
        new_price += 0.01; // Simulate a small increase in price
        stock->price = new_price;
        printf("%s: $%.2f\n", stock->name, new_price);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    add_stock(&(Stock){ "Apple", 120.00 });
    add_stock(&(Stock){ "Google", 700.00 });
    add_stock(&(Stock){ "Microsoft", 90.00 });

    for (int i = 0; i < num_stocks; i++) {
        pthread_create(&threads[num_threads], NULL, track_stock_price, &stocks[i]);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}