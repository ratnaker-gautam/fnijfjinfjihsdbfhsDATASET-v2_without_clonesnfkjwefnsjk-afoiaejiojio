//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    int id;
    char *name;
    float reserve_price;
    float highest_bid;
    int num_bids;
} Item;

typedef struct {
    int id;
    char *name;
    float amount;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];

int main() {
    // Initialize the items
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i + 1;
        items[i].name = malloc(100);
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].reserve_price = 100.0 + (rand() % 100) * 0.01;
        items[i].highest_bid = 0.0;
        items[i].num_bids = 0;
    }

    // Initialize the bids
    for (int i = 0; i < MAX_BIDS; i++) {
        bids[i].id = i + 1;
        bids[i].name = malloc(100);
        sprintf(bids[i].name, "Bidder %d", i + 1);
        bids[i].amount = 0.0;
    }

    // Start the auction
    srand(time(NULL));
    int num_items = MAX_ITEMS;
    while (num_items > 0) {
        // Get the highest bid for each item
        for (int i = 0; i < MAX_ITEMS; i++) {
            items[i].highest_bid = 0.0;
            for (int j = 0; j < MAX_BIDS; j++) {
                if (bids[j].id == items[i].id && bids[j].amount > items[i].highest_bid) {
                    items[i].highest_bid = bids[j].amount;
                }
            }
        }

        // Check if any items have met their reserve price
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].highest_bid >= items[i].reserve_price) {
                // The item has met its reserve price, so remove it from the auction
                num_items--;
                for (int j = 0; j < MAX_BIDS; j++) {
                    if (bids[j].id == items[i].id) {
                        bids[j].id = 0;
                        bids[j].name = NULL;
                        bids[j].amount = 0.0;
                    }
                }
            }
        }

        // Get new bids for the remaining items
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].id != 0) {
                int num_bids = rand() % 10;
                for (int j = 0; j < num_bids; j++) {
                    int bidder_id = rand() % MAX_BIDS;
                    if (bids[bidder_id].id != 0) {
                        float amount = items[i].highest_bid + (rand() % 100) * 0.01;
                        bids[bidder_id].id = items[i].id;
                        bids[bidder_id].name = items[i].name;
                        bids[bidder_id].amount = amount;
                    }
                }
            }
        }

        // Sleep for a bit
        sleep(1);
    }

    // The auction is over, so print the results
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].id != 0) {
            printf("Item %d: %s, Reserve Price: %f, Highest Bid: %f, Bidder: %s\n", items[i].id, items[i].name, items[i].reserve_price, items[i].highest_bid, bids[i].name);
        }
    }

    return 0;
}