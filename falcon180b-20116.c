//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure for each item in the auction
typedef struct {
    char name[50];
    int min_bid;
    int highest_bid;
    int highest_bidder;
} item;

// Function to initialize an item with default values
void init_item(item* i) {
    strcpy(i->name, "Unknown");
    i->min_bid = 0;
    i->highest_bid = 0;
    i->highest_bidder = -1;
}

// Function to print an item
void print_item(item i) {
    printf("Item: %s\n", i.name);
    printf("Minimum bid: $%d\n", i.min_bid);
    printf("Current highest bid: $%d by bidder %d\n", i.highest_bid, i.highest_bidder);
}

// Function to place a bid on an item
void place_bid(item* i, int bidder, int amount) {
    if (amount >= i->min_bid && amount > i->highest_bid) {
        i->highest_bid = amount;
        i->highest_bidder = bidder;
    }
}

// Function to run the auction
void run_auction(item* items, int num_items, int num_bidders) {
    int i, j;
    for (i = 0; i < num_items; i++) {
        printf("Item %d:\n", i+1);
        print_item(items[i]);
    }

    srand(time(NULL));
    for (i = 0; i < num_bidders; i++) {
        for (j = 0; j < num_items; j++) {
            place_bid(&items[j], i, rand() % 1000);
        }
    }

    for (i = 0; i < num_items; i++) {
        printf("Item %d:\n", i+1);
        print_item(items[i]);
    }
}

int main() {
    item items[3];
    init_item(&items[0]);
    init_item(&items[1]);
    init_item(&items[2]);

    run_auction(items, 3, 5);

    return 0;
}