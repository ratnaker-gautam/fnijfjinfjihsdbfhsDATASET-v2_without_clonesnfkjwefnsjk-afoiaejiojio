//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 20
#define MAX_BIDS 100

typedef struct bidder {
    char name[50];
    int bid;
} bidder;

typedef struct item {
    char name[50];
    int price;
} item;

typedef struct bid {
    int bidder_id;
    int item_id;
    int bid_amount;
} bid;

int main() {
    srand(time(NULL));

    // Create bidder and item arrays
    bidder bidders[MAX_BIDDERS];
    item items[MAX_ITEMS];
    bid bids[MAX_BIDS];

    // Initialize bidder and item arrays
    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].bid = 0;
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].price = rand() % 1000 + 1000;
    }

    // Display initial auction items
    printf("Futuristic Auction System\n");
    printf("----------------------------\n");
    printf("Item Name\t\tPrice\n");
    printf("----------------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s\t\t%d\n", items[i].name, items[i].price);
    }

    // Start bidding
    printf("\nBidding has started!\n");
    printf("----------------------------\n");
    printf("Bidder Name\t\tBid Amount\n");
    printf("----------------------------\n");

    int current_bid = 0;
    for (int i = 0; i < MAX_BIDS; i++) {
        bids[i].bidder_id = -1;
        bids[i].item_id = -1;
        bids[i].bid_amount = 0;
    }

    // Bid loop
    while (1) {
        int bidder_id = -1;
        int item_id = -1;
        int bid_amount = 0;

        printf("Bidder %d: ", current_bid + 1);
        fflush(stdout);

        scanf("%d %d %d", &bidder_id, &item_id, &bid_amount);

        for (int i = 0; i < MAX_BIDDERS; i++) {
            if (bidders[i].bid == 0) {
                bidders[i].bid = bidder_id;
                break;
            }
        }

        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].price == 0) {
                items[i].price = item_id;
                break;
            }
        }

        if (bidder_id == -1 || item_id == -1) {
            continue;
        }

        bids[current_bid].bidder_id = bidder_id;
        bids[current_bid].item_id = item_id;
        bids[current_bid].bid_amount = bid_amount;

        if (bid_amount > current_bid) {
            current_bid = bid_amount;
            printf("\nNew highest bid is %d\n", current_bid);
            fflush(stdout);
        }

        printf("\n----------------------------\n");
        printf("Bidder Name\t\tBid Amount\n");
        printf("----------------------------\n");
    }

    return 0;
}