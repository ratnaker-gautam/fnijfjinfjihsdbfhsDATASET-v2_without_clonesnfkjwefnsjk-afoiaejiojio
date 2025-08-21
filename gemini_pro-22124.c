//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double price;
    int quantity;
} Item;

typedef struct {
    char *name;
    double bid;
    char *bidder;
} Bid;

int main() {
    // Create an array of items to be auctioned
    Item items[] = {
        {"Painting 1", 100.0, 1},
        {"Painting 2", 200.0, 1},
        {"Painting 3", 300.0, 1}
    };

    // Create an array of bids
    Bid bids[] = {
        {"Painting 1", 110.0, "John"},
        {"Painting 2", 210.0, "Mary"},
        {"Painting 3", 310.0, "Bob"}
    };

    // Print the items to be auctioned
    printf("Items to be auctioned:\n");
    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        printf(" - %s (%d left, starting price: $%.2f)\n", items[i].name, items[i].quantity, items[i].price);
    }

    // Print the bids
    printf("\nBids:\n");
    for (int i = 0; i < sizeof(bids) / sizeof(Bid); i++) {
        printf(" - %s: bid $%.2f by %s\n", bids[i].name, bids[i].bid, bids[i].bidder);
    }

    // Determine the winners of the auction
    double highestBid[sizeof(items) / sizeof(Item)];
    char *winner[sizeof(items) / sizeof(Item)];
    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        highestBid[i] = items[i].price;
        winner[i] = NULL;
        for (int j = 0; j < sizeof(bids) / sizeof(Bid); j++) {
            if (strcmp(bids[j].name, items[i].name) == 0 && bids[j].bid > highestBid[i]) {
                highestBid[i] = bids[j].bid;
                winner[i] = bids[j].bidder;
            }
        }
    }

    // Print the winners of the auction
    printf("\nWinners of the auction:\n");
    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        printf(" - %s: won by %s for $%.2f\n", items[i].name, winner[i], highestBid[i]);
    }

    return 0;
}