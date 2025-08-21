//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 100
#define MAX_ITEMS 50
#define NAME_LENGTH 30
#define ITEM_NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float currentBid;
} Bidder;

typedef struct {
    char itemName[ITEM_NAME_LENGTH];
    float startingBid;
    float highestBid;
    Bidder highestBidder;
    int isActive;
} AuctionItem;

void initializeAuctions(AuctionItem *items, int count) {
    for (int i = 0; i < count; i++) {
        sprintf(items[i].itemName, "Item %d", i + 1);
        items[i].startingBid = (rand() % 100 + 1) + (rand() % 100) / 100.0;
        items[i].highestBid = items[i].startingBid;
        items[i].isActive = 1;
        strcpy(items[i].highestBidder.name, "No Bids Yet");
        items[i].highestBidder.currentBid = 0.0;
    }
}

void displayItems(AuctionItem *items, int count) {
    printf("\nCurrent Auction Items:\n");
    for (int i = 0; i < count; i++) {
        if (items[i].isActive) {
            printf("Item: %-20s | Starting Bid: $%.2f | Highest Bid: $%.2f by %s\n",
                   items[i].itemName, items[i].startingBid,
                   items[i].highestBid, items[i].highestBidder.name);
        }
    }
}

void placeBid(AuctionItem *items, int count, Bidder *bidder, int itemIndex) {
    if (itemIndex < 0 || itemIndex >= count || !items[itemIndex].isActive) {
        printf("Invalid auction item.\n");
        return;
    }
    
    printf("Enter your bid for %s (current highest bid: $%.2f): $", items[itemIndex].itemName, items[itemIndex].highestBid);
    float bidAmount;
    scanf("%f", &bidAmount);
    
    if (bidAmount > items[itemIndex].highestBid) {
        items[itemIndex].highestBid = bidAmount;
        items[itemIndex].highestBidder = *bidder;
        printf("Congratulations %s! You have the highest bid of $%.2f for %s\n", bidder->name, bidAmount, items[itemIndex].itemName);
    } else {
        printf("Bid amount must be higher than the current highest bid.\n");
    }
}

void closeAuction(AuctionItem *items, int count, int itemIndex) {
    if (itemIndex < 0 || itemIndex >= count) {
        printf("Invalid auction item.\n");
        return;
    }
    
    items[itemIndex].isActive = 0;
    printf("The auction for %s is now closed. Final bid: $%.2f by %s.\n", 
           items[itemIndex].itemName, items[itemIndex].highestBid, items[itemIndex].highestBidder.name);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    AuctionItem auctionItems[MAX_ITEMS];
    Bidder bidders[MAX_BIDDERS];
    
    int bidderCount = 0, itemCount = 5;
    
    // Initialize auction items
    initializeAuctions(auctionItems, itemCount);
    
    // Collect bid information
    while (bidderCount < MAX_BIDDERS) {
        printf("Enter bidder name (or type 'exit' to finish): ");
        scanf("%s", bidders[bidderCount].name);
        
        if (strcmp(bidders[bidderCount].name, "exit") == 0) {
            break;
        }
        
        bidders[bidderCount].currentBid = 0.0; 
        bidderCount++;
        
        // Bidding process
        displayItems(auctionItems, itemCount);
        printf("Select an item number to bid (1-%d): ", itemCount);
        int selectedItem;
        scanf("%d", &selectedItem);
        placeBid(auctionItems, itemCount, &bidders[bidderCount - 1], selectedItem - 1);
    }

    // Closing auctions
    for (int i = 0; i < itemCount; i++) {
        closeAuction(auctionItems, itemCount, i);
    }
    
    return 0;
}