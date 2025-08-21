//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int bid;
} Bidder;

typedef struct {
    char *item;
    int reserve_price;
    Bidder *highest_bidder;
    int num_bidders;
} AuctionItem;

void print_bidder(Bidder *bidder) {
    printf("Name: %s, Bid: %d\n", bidder->name, bidder->bid);
}

void print_auction_item(AuctionItem *item) {
    printf("Item: %s, Reserve Price: %d\n", item->item, item->reserve_price);
    if (item->highest_bidder != NULL) {
        printf("Highest Bidder: ");
        print_bidder(item->highest_bidder);
    }
    printf("Number of Bidders: %d\n", item->num_bidders);
}

int main() {
    // Create an array of auction items.
    AuctionItem items[] = {
        {"Mona Lisa", 1000000, NULL, 0},
        {"Starry Night", 500000, NULL, 0},
        {"The Scream", 400000, NULL, 0},
        {"Guernica", 300000, NULL, 0},
        {"The Persistence of Memory", 200000, NULL, 0}
    };

    // Get the number of items in the array.
    int num_items = sizeof(items) / sizeof(AuctionItem);

    // Create an array of bidders.
    Bidder bidders[] = {
        {"Alice", 100000},
        {"Bob", 500000},
        {"Carol", 400000},
        {"Dave", 300000},
        {"Eve", 200000}
    };

    // Get the number of bidders in the array.
    int num_bidders = sizeof(bidders) / sizeof(Bidder);

    // Run the auction.
    for (int i = 0; i < num_items; i++) {
        AuctionItem *item = &items[i];

        // Print the item up for auction.
        printf("Item up for auction: ");
        print_auction_item(item);

        // Get bids from the bidders.
        for (int j = 0; j < num_bidders; j++) {
            Bidder *bidder = &bidders[j];

            // Get the bidder's bid.
            int bid = bidder->bid;

            // If the bid is higher than the reserve price and higher than the current highest bid, update the highest bid.
            if (bid > item->reserve_price && (item->highest_bidder == NULL || bid > item->highest_bidder->bid)) {
                item->highest_bidder = bidder;
            }
        }

        // Print the winning bid.
        if (item->highest_bidder != NULL) {
            printf("Winning bid: ");
            print_bidder(item->highest_bidder);
        } else {
            printf("No bids met the reserve price.\n");
        }
    }

    return 0;
}