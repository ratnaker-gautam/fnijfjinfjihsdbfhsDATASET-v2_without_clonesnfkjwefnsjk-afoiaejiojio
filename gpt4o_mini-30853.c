//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDS 100
#define MAX_USERS 50
#define ITEM_NAME_LENGTH 50

typedef struct {
    char username[30];
    float bidAmount;
} Bid;

typedef struct {
    char itemName[ITEM_NAME_LENGTH];
    float startingPrice;
    float currentPrice;
    int bidCount;
    Bid bids[MAX_BIDS];
    time_t endTime;
} AuctionItem;

void initializeAuctionItem(AuctionItem *item, const char *name, float startingPrice, int durationMinutes) {
    strcpy(item->itemName, name);
    item->startingPrice = startingPrice;
    item->currentPrice = startingPrice;
    item->bidCount = 0;
    item->endTime = time(NULL) + durationMinutes * 60;
}

void placeBid(AuctionItem *item, const char *username, float bidAmount) {
    if (item->bidCount >= MAX_BIDS) {
        printf("Error: Maximum number of bids reached for %s.\n", item->itemName);
        return;
    }

    if (bidAmount > item->currentPrice) {
        strcpy(item->bids[item->bidCount].username, username);
        item->bids[item->bidCount].bidAmount = bidAmount;
        item->currentPrice = bidAmount;
        item->bidCount++;
        printf("Bid placed successfully by %s for %.2f on item: %s\n", username, bidAmount, item->itemName);
    } else {
        printf("Error: Bid must be greater than the current price of %.2f.\n", item->currentPrice);
    }
}

void displayAuctionItem(const AuctionItem *item) {
    printf("\nItem: %s\n", item->itemName);
    printf("Starting Price: %.2f\n", item->startingPrice);
    printf("Current Price: %.2f\n", item->currentPrice);
    printf("Total Bids: %d\n", item->bidCount);
    printf("Auction ends in: %ld seconds\n", item->endTime - time(NULL));
    printf("Bids:\n");
    for (int i = 0; i < item->bidCount; i++) {
        printf("  %s - %.2f\n", item->bids[i].username, item->bids[i].bidAmount);
    }
}

void displayWinner(const AuctionItem *item) {
    if (item->bidCount == 0) {
        printf("No bids placed for item: %s. Auction cancelled!\n", item->itemName);
        return;
    }

    Bid highestBid = item->bids[0];
    for (int i = 1; i < item->bidCount; i++) {
        if (item->bids[i].bidAmount > highestBid.bidAmount) {
            highestBid = item->bids[i];
        }
    }
    printf("Winner of the auction for '%s' is %s with a bid of %.2f!\n", item->itemName, highestBid.username, highestBid.bidAmount);
}

int main() {
    AuctionItem item;
    initializeAuctionItem(&item, "Vintage Guitar", 100.00, 2);  // 2 minutes auction

    char username[30];
    float bidAmount;
    
    displayAuctionItem(&item);

    while (time(NULL) < item.endTime) {
        printf("\nEnter your username: ");
        scanf("%s", username);
        printf("Enter your bid amount: ");
        scanf("%f", &bidAmount);
        placeBid(&item, username, bidAmount);
        displayAuctionItem(&item);
    }
    
    printf("\nAuction ended!\n");
    displayWinner(&item);

    return 0;
}