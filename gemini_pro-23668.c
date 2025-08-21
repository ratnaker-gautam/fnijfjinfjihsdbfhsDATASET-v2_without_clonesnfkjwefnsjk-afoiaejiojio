//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 10
#define MAX_BIDS 10

typedef struct {
    char name[50];
    float price;
} Bid;

typedef struct {
    char name[50];
    float reserve_price;
    int num_bids;
    Bid bids[MAX_BIDS];
} Auction;

int main() {
    Auction auctions[MAX_AUCTIONS];
    int num_auctions = 0;

    // Create some sample auctions
    strcpy(auctions[0].name, "Mona Lisa");
    auctions[0].reserve_price = 1000000.0;
    strcpy(auctions[1].name, "Starry Night");
    auctions[1].reserve_price = 500000.0;
    strcpy(auctions[2].name, "The Scream");
    auctions[2].reserve_price = 300000.0;
    num_auctions = 3;

    // Run the auction
    int auction_index;
    float bid_price;
    char bidder_name[50];
    for (auction_index = 0; auction_index < num_auctions; auction_index++) {
        printf("Current auction: %s\n", auctions[auction_index].name);
        printf("Reserve price: %f\n", auctions[auction_index].reserve_price);

        // Get bids
        int num_bids = 0;
        while (num_bids < MAX_BIDS) {
            printf("Enter your bid (or enter to finish): ");
            if (scanf("%f", &bid_price) != 1) {
                break;
            }
            printf("Enter your name: ");
            scanf("%s", bidder_name);

            // Add bid to array
            strcpy(auctions[auction_index].bids[num_bids].name, bidder_name);
            auctions[auction_index].bids[num_bids].price = bid_price;
            num_bids++;
        }

        // Find the highest bid
        int highest_bid_index = -1;
        float highest_bid = 0.0;
        for (int i = 0; i < num_bids; i++) {
            if (auctions[auction_index].bids[i].price > highest_bid) {
                highest_bid_index = i;
                highest_bid = auctions[auction_index].bids[i].price;
            }
        }

        // Print the winner
        if (highest_bid_index == -1) {
            printf("No bids received.\n");
        } else {
            printf("The winner is %s with a bid of %f.\n", auctions[auction_index].bids[highest_bid_index].name, highest_bid);
        }
    }

    return 0;
}