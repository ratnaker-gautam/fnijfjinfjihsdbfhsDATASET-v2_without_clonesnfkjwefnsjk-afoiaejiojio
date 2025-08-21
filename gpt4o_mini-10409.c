//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50

typedef struct {
    char itemName[50];
    int startingBid;
    int currentBid;
    char highestBidder[50];
    time_t endTime;
    int isActive;
} AuctionItem;

typedef struct {
    char name[50];
    int bidCount;
} Bidder;

AuctionItem auctionItems[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int itemCount = 0;
int bidderCount = 0;

void initializeAuction() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        auctionItems[i].isActive = 0;
    }
}

void addBidder(char *name) {
    if (bidderCount < MAX_BIDDERS) {
        strcpy(bidders[bidderCount].name, name);
        bidders[bidderCount].bidCount = 0;
        bidderCount++;
        printf("Bidder %s added.\n", name);
    } else {
        printf("Bidder limit reached.\n");
    }
}

void addItem(char *name, int startingBid, int duration) {
    if (itemCount < MAX_ITEMS) {
        strcpy(auctionItems[itemCount].itemName, name);
        auctionItems[itemCount].startingBid = startingBid;
        auctionItems[itemCount].currentBid = startingBid;
        auctionItems[itemCount].endTime = time(NULL) + duration;
        auctionItems[itemCount].isActive = 1;
        itemCount++;
        printf("Item %s added to auction.\n", name);
    } else {
        printf("Auction item limit reached.\n");
    }
}

void placeBid(char *bidderName, char *itemName, int bidAmount) {
    for (int i = 0; i < itemCount; i++) {
        if (auctionItems[i].isActive && strcmp(auctionItems[i].itemName, itemName) == 0) {
            if (bidAmount > auctionItems[i].currentBid) {
                time_t now = time(NULL);
                if (now < auctionItems[i].endTime) {
                    auctionItems[i].currentBid = bidAmount;
                    strcpy(auctionItems[i].highestBidder, bidderName);
                    bidders[bidderCount - 1].bidCount++;
                    printf("Bid of %d placed on %s by %s.\n", bidAmount, itemName, bidderName);
                } else {
                    printf("Auction for %s has ended.\n", itemName);
                }
            } else {
                printf("Bid amount must be greater than current bid.\n");
            }
            return;
        }
    }
    printf("Item %s not found or is inactive.\n", itemName);
}

void endAuction() {
    time_t now = time(NULL);
    for (int i = 0; i < itemCount; i++) {
        if (auctionItems[i].isActive && now >= auctionItems[i].endTime) {
            auctionItems[i].isActive = 0;
            if (strlen(auctionItems[i].highestBidder) > 0) {
                printf("Auction for %s ended. Winner: %s with bid of %d.\n", auctionItems[i].itemName, auctionItems[i].highestBidder, auctionItems[i].currentBid);
            } else {
                printf("Auction for %s ended with no bids.\n", auctionItems[i].itemName);
            }
        }
    }
}

void displayActiveItems() {
    printf("\nActive Auction Items:\n");
    for (int i = 0; i < itemCount; i++) {
        if (auctionItems[i].isActive) {
            printf("Item: %s | Current Bid: %d | Highest Bidder: %s\n", auctionItems[i].itemName, auctionItems[i].currentBid, auctionItems[i].highestBidder);
        }
    }
}

int main() {
    initializeAuction();

    addBidder("Alice");
    addBidder("Bob");
    
    addItem("Vintage Clock", 100, 30);
    addItem("Antique Vase", 150, 30);
    
    displayActiveItems();
    
    placeBid("Alice", "Vintage Clock", 120);
    placeBid("Bob", "Antique Vase", 160);
    placeBid("Bob", "Vintage Clock", 130); // Invalid as current bid is 120
    placeBid("Alice", "Antique Vase", 155); // Invalid as current bid is 160
    
    endAuction();
    displayActiveItems();

    return 0;
}