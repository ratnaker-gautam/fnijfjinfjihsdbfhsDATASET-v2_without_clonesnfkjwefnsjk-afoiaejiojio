//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define MAX_NAME_LENGTH 50
#define MAX_ITEM_NAME_LENGTH 100

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    float startingPrice;
    float currentPrice;
    char highestBidder[MAX_NAME_LENGTH];
    time_t auctionEndTime;
    int isActive;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float balance;
} Bidder;

Item auctionItems[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int totalItems = 0;
int totalBidders = 0;

void initializeBidder(const char *name, float balance) {
    if (totalBidders < MAX_BIDDERS) {
        strcpy(bidders[totalBidders].name, name);
        bidders[totalBidders].balance = balance;
        totalBidders++;
    } else {
        printf("Maximum number of bidders reached!\n");
    }
}

void addItem(const char *name, float startingPrice) {
    if (totalItems < MAX_ITEMS) {
        strcpy(auctionItems[totalItems].name, name);
        auctionItems[totalItems].startingPrice = startingPrice;
        auctionItems[totalItems].currentPrice = startingPrice;
        auctionItems[totalItems].isActive = 1;
        auctionItems[totalItems].auctionEndTime = time(NULL) + 3600; // 1 hour auction
        snprintf(auctionItems[totalItems].highestBidder, sizeof(auctionItems[totalItems].highestBidder), "None");
        totalItems++;
    } else {
        printf("Maximum number of items reached!\n");
    }
}

void placeBid(const char *itemName, const char *bidderName, float bidAmount) {
    for (int i = 0; i < totalItems; i++) {
        if (strcmp(auctionItems[i].name, itemName) == 0 && auctionItems[i].isActive) {
            if (bidAmount > auctionItems[i].currentPrice) {
                for (int j = 0; j < totalBidders; j++) {
                    if (strcmp(bidders[j].name, bidderName) == 0) {
                        if (bidders[j].balance >= bidAmount) {
                            bidders[j].balance -= bidAmount;
                            auctionItems[i].currentPrice = bidAmount;
                            strcpy(auctionItems[i].highestBidder, bidderName);
                            printf("%s successfully placed a bid of %.2f on %s\n", bidderName, bidAmount, itemName);
                            return;
                        } else {
                            printf("%s does not have enough balance to place the bid!\n", bidderName);
                            return;
                        }
                    }
                }
                printf("Bidder %s not found!\n", bidderName);
                return;
            } else {
                printf("Bid amount must be higher than the current price %.2f!\n", auctionItems[i].currentPrice);
                return;
            }
        }
    }
    printf("Item %s is not available for bidding or does not exist!\n", itemName);
}

void endAuction() {
    time_t currentTime = time(NULL);
    for (int i = 0; i < totalItems; i++) {
        if (auctionItems[i].isActive && difftime(currentTime, auctionItems[i].auctionEndTime) >= 0) {
            auctionItems[i].isActive = 0;
            if (strcmp(auctionItems[i].highestBidder, "None") != 0) {
                printf("Auction for %s has ended. Highest bidder: %s with a bid of %.2f\n",
                        auctionItems[i].name, auctionItems[i].highestBidder, auctionItems[i].currentPrice);
            } else {
                printf("Auction for %s has ended. No bids were placed.\n", auctionItems[i].name);
            }
        }
    }
}

void showActiveItems() {
    printf("Active Auction Items:\n");
    for (int i = 0; i < totalItems; i++) {
        if (auctionItems[i].isActive) {
            printf("Item: %s, Current Price: %.2f, Highest Bidder: %s\n",
                   auctionItems[i].name, auctionItems[i].currentPrice, auctionItems[i].highestBidder);
        }
    }
}

int main() {
    printf("Welcome to the Futuristic Digital Auction System!\n");

    initializeBidder("Alice", 1000.0);
    initializeBidder("Bob", 500.0);
    initializeBidder("Charlie", 750.0);

    addItem("Holo-Projector", 300.0);
    addItem("Quantum Phone", 600.0);
    addItem("Virtual Reality Headset", 200.0);

    showActiveItems();

    placeBid("Holo-Projector", "Alice", 350.0);
    placeBid("Quantum Phone", "Bob", 650.0);
    placeBid("Virtual Reality Headset", "Charlie", 250.0);

    sleep(2); // Simulate delay
    endAuction();
    showActiveItems();

    return 0;
}