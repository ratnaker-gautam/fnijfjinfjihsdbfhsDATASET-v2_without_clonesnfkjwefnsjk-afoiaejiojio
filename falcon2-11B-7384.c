//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BID 1000

// Structure for Bid object
typedef struct {
    int bid;
    char bidder[50];
} Bid;

// Function to add a new bid
void addBid(Bid* bids, int numBids, int bid) {
    // Check if the bid is within the limit
    if (bid > MAX_BID) {
        printf("Bid exceeds the maximum limit.\n");
        return;
    }

    // Check if the bidder already exists
    for (int i = 0; i < numBids; i++) {
        if (strcmp(bids[i].bidder, bids[numBids - 1].bidder) == 0) {
            printf("The same bidder cannot place multiple bids.\n");
            return;
        }
    }

    // Add the new bid
    bids[numBids].bid = bid;
    strcpy(bids[numBids].bidder, "New Bidder");
    numBids++;
}

// Function to print the bid history
void printBidHistory(Bid* bids, int numBids) {
    printf("Bid History:\n");
    for (int i = 0; i < numBids; i++) {
        printf("%d - %s\n", bids[i].bid, bids[i].bidder);
    }
}

int main() {
    Bid bids[MAX_BID];
    int numBids = 0;

    // Initialize the bid array
    for (int i = 0; i < MAX_BID; i++) {
        bids[i].bid = 0;
        strcpy(bids[i].bidder, "");
    }

    // Add some bids
    addBid(bids, numBids, 100);
    addBid(bids, numBids, 200);
    addBid(bids, numBids, 300);

    // Print the bid history
    printf("Bid History:\n");
    printBidHistory(bids, numBids);

    return 0;
}