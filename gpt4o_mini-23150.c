//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 10
#define MAX_BIDS 10
#define NAME_LENGTH 30

typedef struct {
    char bidderName[NAME_LENGTH];
    float bidAmount;
} Bid;

typedef struct {
    char itemName[NAME_LENGTH];
    Bid bids[MAX_BIDS];
    int bidCount;
    float startingPrice;
    float highestBid;
    char highestBidder[NAME_LENGTH];
} Auction;

Auction auctions[MAX_AUCTIONS];
int auctionCount = 0;

void initializeAuction(Auction *auction, const char *itemName, float startingPrice) {
    strncpy(auction->itemName, itemName, NAME_LENGTH - 1);
    auction->startingPrice = startingPrice;
    auction->highestBid = startingPrice;
    auction->bidCount = 0;
    memset(auction->highestBidder, 0, NAME_LENGTH);
}

void placeBid(Auction *auction, const char *bidderName, float bidAmount) {
    if (auction->bidCount >= MAX_BIDS) {
        printf("Max bids reached for auction: %s\n", auction->itemName);
        return;
    }

    if (bidAmount > auction->highestBid) {
        Bid newBid;
        strncpy(newBid.bidderName, bidderName, NAME_LENGTH - 1);
        newBid.bidAmount = bidAmount;

        auction->bids[auction->bidCount++] = newBid;
        auction->highestBid = bidAmount;
        strncpy(auction->highestBidder, bidderName, NAME_LENGTH - 1);

        printf("%s successfully placed a bid of %.2f on %s!\n", bidderName, bidAmount, auction->itemName);
    } else {
        printf("Bid of %.2f is too low. Current highest bid is %.2f\n", bidAmount, auction->highestBid);
    }
}

void displayAuction(Auction *auction) {
    printf("Auction Item: %s\n", auction->itemName);
    printf("Starting Price: %.2f\n", auction->startingPrice);
    printf("Highest Bid: %.2f by %s\n", auction->highestBid, auction->highestBidder[0] ? auction->highestBidder : "No bids yet");
    printf("Number of Bids: %d\n", auction->bidCount);
    printf("Bids:\n");
    for (int i = 0; i < auction->bidCount; i++) {
        printf("- Bidder: %s, Amount: %.2f\n", auction->bids[i].bidderName, auction->bids[i].bidAmount);
    }
    printf("\n");
}

void createAuction(const char *itemName, float startingPrice) {
    if (auctionCount >= MAX_AUCTIONS) {
        printf("Max auctions reached. Unable to create new auction for %s\n", itemName);
        return;
    }

    initializeAuction(&auctions[auctionCount], itemName, startingPrice);
    auctionCount++;
    printf("Auction created for %s with starting price %.2f\n", itemName, startingPrice);
}

void endAuction(Auction *auction) {
    if (auction->bidCount == 0) {
        printf("Auction for %s ended with no bids.\n", auction->itemName);
    } else {
        printf("Auction for %s won by %s with a bid of %.2f!\n", auction->itemName, auction->highestBidder, auction->highestBid);
    }
}

int main() {
    createAuction("Antique Vase", 50.00);
    createAuction("Vintage Clock", 30.00);

    placeBid(&auctions[0], "Alice", 60.00);
    placeBid(&auctions[0], "Bob", 55.00);
    placeBid(&auctions[0], "Charlie", 70.00);

    placeBid(&auctions[1], "David", 40.00);
    placeBid(&auctions[1], "Eve", 25.00);
    placeBid(&auctions[1], "Frank", 35.00);

    for (int i = 0; i < auctionCount; i++) {
        displayAuction(&auctions[i]);
        endAuction(&auctions[i]);
    }
    
    return 0;
}