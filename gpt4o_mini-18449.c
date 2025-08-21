//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100
#define MAX_USERS 100

typedef struct {
    int id;
    char name[50];
    float startingPrice;
    int currentBidIndex;
} AuctionItem;

typedef struct {
    int itemId;
    char bidderName[50];
    float bidAmount;
} Bid;

typedef struct {
    char username[50];
} User;

AuctionItem items[MAX_ITEMS];
Bid bids[MAX_BIDS];
User users[MAX_USERS];
int itemCount = 0, bidCount = 0, userCount = 0;

void addUser(const char *username) {
    strcpy(users[userCount].username, username);
    userCount++;
}

void addItem(const char *name, float startingPrice) {
    items[itemCount].id = itemCount + 1;
    strcpy(items[itemCount].name, name);
    items[itemCount].startingPrice = startingPrice;
    items[itemCount].currentBidIndex = -1; // No bids yet
    itemCount++;
}

void placeBid(int itemId, const char *bidderName, float bidAmount) {
    if(itemId < 1 || itemId > itemCount) {
        printf("Invalid item ID.\n");
        return;
    }
    
    AuctionItem *item = &items[itemId - 1];

    if(bidAmount <= item->startingPrice) {
        printf("Bid must be higher than starting price (%.2f).\n", item->startingPrice);
        return;
    }
    
    if(item->currentBidIndex >= 0) {
        Bid *currentBid = &bids[item->currentBidIndex];
        if(bidAmount <= currentBid->bidAmount) {
            printf("Bid must be higher than the current bid (%.2f).\n", currentBid->bidAmount);
            return;
        }
    }

    // Place new bid
    bids[bidCount].itemId = itemId;
    strcpy(bids[bidCount].bidderName, bidderName);
    bids[bidCount].bidAmount = bidAmount;
    
    // Update the current bid index for the item
    item->currentBidIndex = bidCount;
    bidCount++;
    printf("Bid successful! Bidder: %s, Amount: %.2f for item: %s\n", bidderName, bidAmount, item->name);
}

void displayItems() {
    printf("\nAvailable Auction Items:\n");
    for(int i = 0; i < itemCount; i++) {
        AuctionItem *item = &items[i];
        printf("Item ID: %d, Name: %s, Starting Price: %.2f\n", 
               item->id, item->name, item->startingPrice);
        if(item->currentBidIndex >= 0) {
            Bid *currentBid = &bids[item->currentBidIndex];
            printf("Current Bid: %.2f by %s\n", currentBid->bidAmount, currentBid->bidderName);
        } else {
            printf("No bids placed yet.\n");
        }
    }
}

void displayBids() {
    printf("\nAll Bids:\n");
    for(int i = 0; i < bidCount; i++) {
        Bid *bid = &bids[i];
        printf("Item ID: %d, Bidder: %s, Amount: %.2f\n", 
               bid->itemId, bid->bidderName, bid->bidAmount);
    }
}

int main() {
    // Adding test users
    addUser("Alice");
    addUser("Bob");
    
    // Adding test auction items
    addItem("Laptop", 500.00);
    addItem("Smartphone", 200.00);
    addItem("Tablet", 300.00);

    // Display items available for bidding
    displayItems();

    // Simulating bids
    placeBid(1, "Alice", 600.00); // Valid Bid
    placeBid(1, "Bob", 550.00);   // Invalid Bid (too low)
    placeBid(1, "Bob", 650.00);   // Valid Bid
    placeBid(2, "Alice", 150.00); // Invalid Bid (too low)
    placeBid(2, "Bob", 250.00);   // Valid Bid

    // Display bids made
    displayBids();

    // Display updated items after bidding
    displayItems();

    return 0;
}