//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    char* name;
    int price;
    int quantity;
};

struct Bid {
    int amount;
    char* name;
};

struct Auction {
    struct Item* item;
    struct Bid* bids;
    int num_bids;
};

void print_auction(struct Auction* auction) {
    printf("Auction: %s\n", auction->item->name);
    printf("Current price: %d\n", auction->item->price);
    printf("Number of bids: %d\n", auction->num_bids);
    for (int i = 0; i < auction->num_bids; i++) {
        printf("Bid %d: %d - %s\n", i, auction->bids[i].amount, auction->bids[i].name);
    }
}

int main() {
    struct Item item = {
        "Item 1",
        100,
        1
    };

    struct Bid bids[5] = {
        { 105, "Alice" },
        { 110, "Bob" },
        { 115, "Charlie" },
        { 120, "David" },
        { 125, "Eve" }
    };

    struct Auction auction = {
        &item,
        bids,
        5
    };

    print_auction(&auction);

    return 0;
}