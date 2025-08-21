//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_AUCTIONS 5
#define MAX_NAME_LEN 50

typedef struct {
    char bidderName[MAX_NAME_LEN];
    float bidAmount;
} Bid;

typedef struct {
    char itemName[MAX_NAME_LEN];
    float startingPrice;
    float highestBid;
    Bid highestBidder;
    time_t endTime;
    int isActive;
} Auction;

Auction auctions[MAX_AUCTIONS];
int auctionCount = 0;

void createAuction(char *itemName, float startingPrice, int duration) {
    if (auctionCount >= MAX_AUCTIONS) {
        printf("Max auctions reached!\n");
        return;
    }
    
    Auction newAuction;
    strncpy(newAuction.itemName, itemName, MAX_NAME_LEN);
    newAuction.startingPrice = startingPrice;
    newAuction.highestBid = startingPrice;
    newAuction.isActive = 1;
    
    time(&newAuction.endTime);
    newAuction.endTime += duration;

    auctions[auctionCount++] = newAuction;
    printf("Auction created for %s starting at %.2f for %d seconds.\n", itemName, startingPrice, duration);
}

void placeBid(int auctionIndex, char *bidderName, float bidAmount) {
    if (auctionIndex >= auctionCount || auctionIndex < 0) {
        printf("Invalid auction index!\n");
        return;
    }
    Auction *auction = &auctions[auctionIndex];

    if (!auction->isActive || time(NULL) > auction->endTime) {
        printf("Auction for %s is no longer active.\n", auction->itemName);
        return;
    }

    if (bidAmount <= auction->highestBid) {
        printf("Bid must be higher than the current highest bid of %.2f.\n", auction->highestBid);
        return;
    }

    auction->highestBid = bidAmount;
    strncpy(auction->highestBidder.bidderName, bidderName, MAX_NAME_LEN);
    auction->highestBidder.bidAmount = bidAmount;

    printf("%s placed a bid of %.2f for %s.\n", bidderName, bidAmount, auction->itemName);
}

void closeAuction(int auctionIndex) {
    if (auctionIndex >= auctionCount || auctionIndex < 0) {
        printf("Invalid auction index!\n");
        return;
    }
    Auction *auction = &auctions[auctionIndex];

    if (!auction->isActive) {
        printf("Auction for %s is already closed.\n", auction->itemName);
        return;
    }

    auction->isActive = 0;
    if (auction->highestBidder.bidAmount > 0) {
        printf("Auction for %s closed. Winner: %s with bid of %.2f.\n",
               auction->itemName, auction->highestBidder.bidderName, auction->highestBid);
    } else {
        printf("Auction for %s closed with no bids placed.\n", auction->itemName);
    }
}

void displayAuctions() {
    printf("\nCurrent Auctions:\n");
    for (int i = 0; i < auctionCount; i++) {
        if (auctions[i].isActive) {
            printf("Auction %d: Item = %s, Starting Price = %.2f, Current Highest Bid = %.2f, Ends In = %ld seconds\n",
                   i, auctions[i].itemName, auctions[i].startingPrice, auctions[i].highestBid,
                   (long)(auctions[i].endTime - time(NULL)));
        } else {
            printf("Auction %d: Item = %s, Winner = %s, Winning Bid = %.2f\n",
                   i, auctions[i].itemName, auctions[i].highestBidder.bidderName, auctions[i].highestBid);
        }
    }
}

int main() {
    createAuction("Vintage Clock", 50.0, 30);
    createAuction("Painting", 100.0, 60);
    
    displayAuctions();
    
    placeBid(0, "Alice", 55.0);
    placeBid(1, "Bob", 120.0);
    placeBid(0, "Charlie", 60.0);
    placeBid(0, "Alice", 65.0);

    sleep(35); // simulate time passing

    closeAuction(0);
    closeAuction(1);
    
    displayAuctions();

    return 0;
}