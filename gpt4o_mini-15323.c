//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define ITEM_NAME_LENGTH 100
#define BIDDER_NAME_LENGTH 100

typedef struct {
    char name[ITEM_NAME_LENGTH];
    uint32_t startingPrice;
    uint32_t highestBid;
    char highestBidder[BIDDER_NAME_LENGTH];
    uint32_t isActive; // 1 for active, 0 for inactive
} Item;

typedef struct {
    char name[BIDDER_NAME_LENGTH];
    uint32_t maxBid;
} Bidder;

Item auctionItems[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
uint32_t itemCount = 0, bidderCount = 0;

void initAuction() {
    itemCount = 0;
    bidderCount = 0;
}

void addItem(char *name, uint32_t startingPrice) {
    if (itemCount < MAX_ITEMS) {
        strcpy(auctionItems[itemCount].name, name);
        auctionItems[itemCount].startingPrice = startingPrice;
        auctionItems[itemCount].highestBid = startingPrice;
        auctionItems[itemCount].isActive = 1;
        strcpy(auctionItems[itemCount].highestBidder, "None");
        itemCount++;
        printf("Item '%s' added to auction with starting price %u.\n", name, startingPrice);
    } else {
        printf("Maximum items limit reached!\n");
    }
}

void addBidder(char *name, uint32_t maxBid) {
    if (bidderCount < MAX_BIDDERS) {
        strcpy(bidders[bidderCount].name, name);
        bidders[bidderCount].maxBid = maxBid;
        bidderCount++;
        printf("Bidder '%s' added with a maximum bid of %u.\n", name, maxBid);
    } else {
        printf("Maximum bidders limit reached!\n");
    }
}

void placeBid(char *bidderName, char *itemName, uint32_t bidAmount) {
    for (uint32_t i = 0; i < itemCount; i++) {
        if (auctionItems[i].isActive && strcmp(auctionItems[i].name, itemName) == 0) {
            if (bidAmount > auctionItems[i].highestBid && bidAmount <= UINT32_MAX) {
                strcpy(auctionItems[i].highestBidder, bidderName);
                auctionItems[i].highestBid = bidAmount;
                printf("Bid of %u placed by '%s' for item '%s'.\n", bidAmount, bidderName, itemName);
            } else {
                printf("Bid invalid. Must be higher than current highest bid (%u).\n", auctionItems[i].highestBid);
            }
            return;
        }
    }
    printf("Item '%s' not found or auction is closed.\n", itemName);
}

void endAuction(char *itemName) {
    for (uint32_t i = 0; i < itemCount; i++) {
        if (strcmp(auctionItems[i].name, itemName) == 0) {
            auctionItems[i].isActive = 0; // Mark item as inactive
            printf("Auction for item '%s' has ended. Highest bid: %u by '%s'.\n", 
                    itemName, auctionItems[i].highestBid, auctionItems[i].highestBidder);
            return;
        }
    }
    printf("Item '%s' is not found.\n", itemName);
}

void displayItems() {
    printf("\n===== Auction Items =====\n");
    for (uint32_t i = 0; i < itemCount; i++) {
        printf("Item: %s, Starting Price: %u, Highest Bid: %u, Highest Bidder: %s, Active: %s\n",
                auctionItems[i].name, auctionItems[i].startingPrice,
                auctionItems[i].highestBid, auctionItems[i].highestBidder,
                auctionItems[i].isActive ? "Yes" : "No");
    }
}

int main() {
    initAuction();
    addItem("Antique Vase", 100);
    addItem("Vintage Car", 1500);
    addBidder("Alice", 200);
    addBidder("Bob", 3000);
    displayItems();

    placeBid("Alice", "Antique Vase", 120);
    placeBid("Bob", "Antique Vase", 250);
    placeBid("Alice", "Vintage Car", 1400);
    placeBid("Bob", "Vintage Car", 1800);
    
    displayItems();
    
    endAuction("Antique Vase");
    displayItems();

    return 0;
}