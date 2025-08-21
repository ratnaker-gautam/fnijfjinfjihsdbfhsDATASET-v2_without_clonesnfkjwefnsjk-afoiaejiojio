//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BID 10000
#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int start_price;
    int current_price;
    int num_bids;
} Item;

Item items[MAX_ITEMS] = {
    {"Laptop", 5000, 5000, 0},
    {"Smartphone", 3000, 3000, 0},
    {"Watch", 2000, 2000, 0},
    {"Jewellery", 1000, 1000, 0},
    {"Electronics", 4000, 4000, 0},
    {"Books", 2500, 2500, 0},
    {"Clothing", 1500, 1500, 0},
    {"Accessories", 800, 800, 0},
    {"Home Appliances", 3500, 3500, 0},
    {"Other", 2000, 2000, 0}
};

void place_bid(Item *item) {
    int bid = rand() % MAX_BID;

    if (bid > item->current_price) {
        item->current_price = bid;
        item->num_bids++;
    }
}

int main() {
    int num_rounds = 10;

    for (int round = 0; round < num_rounds; round++) {
        for (int i = 0; i < MAX_ITEMS; i++) {
            place_bid(&items[i]);
        }
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: Current Price: %d, Number of Bids: %d\n", items[i].name, items[i].current_price, items[i].num_bids);
    }

    return 0;
}