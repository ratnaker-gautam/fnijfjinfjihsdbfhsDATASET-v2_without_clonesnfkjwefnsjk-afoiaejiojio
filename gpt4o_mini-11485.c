//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 5
#define MAX_LENGTH 100

typedef struct {
    int itemId;
    char itemName[MAX_LENGTH];
    float startingBid;
    float currentBid;
    int highestBidderId;
} AuctionItem;

typedef struct {
    int bidderId;
    char bidderName[MAX_LENGTH];
    float currentBalance;
} Bidder;

AuctionItem items[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int itemCounter = 0;
int bidderCounter = 0;

void displayItems() {
    printf("\nAvailable Auction Items:\n");
    for (int i = 0; i < itemCounter; i++) {
        printf("Item ID: %d, Name: %s, Starting Bid: $%.2f, Current Bid: $%.2f, Highest Bidder ID: %d\n",
            items[i].itemId, items[i].itemName, items[i].startingBid, items[i].currentBid, items[i].highestBidderId);
    }
}

void addItem(char *name, float startingBid) {
    items[itemCounter].itemId = itemCounter + 1;
    strcpy(items[itemCounter].itemName, name);
    items[itemCounter].startingBid = startingBid;
    items[itemCounter].currentBid = startingBid;
    items[itemCounter].highestBidderId = -1;

    itemCounter++;
}

void addBidder(char *name, float balance) {
    bidders[bidderCounter].bidderId = bidderCounter + 1;
    strcpy(bidders[bidderCounter].bidderName, name);
    bidders[bidderCounter].currentBalance = balance;

    bidderCounter++;
}

void placeBid(int itemIndex, int bidderIndex, float bidAmount) {
    if (bidderIndex >= bidderCounter || itemIndex >= itemCounter) {
        printf("Invalid bidder or item index\n");
        return;
    }

    if (bidAmount <= items[itemIndex].currentBid) {
        printf("Bid amount must be higher than the current bid of $%.2f\n", items[itemIndex].currentBid);
        return;
    }

    if (bidAmount > bidders[bidderIndex].currentBalance) {
        printf("Bidder does not have sufficient balance for this bid.\n");
        return;
    }

    // Update current bid and highest bidder info
    items[itemIndex].currentBid = bidAmount;
    items[itemIndex].highestBidderId = bidders[bidderIndex].bidderId;
    bidders[bidderIndex].currentBalance -= bidAmount;

    printf("Bid placed successfully! New current bid for item '%s' is $%.2f by bidder '%s'.\n",
        items[itemIndex].itemName, items[itemIndex].currentBid, bidders[bidderIndex].bidderName);
}

void showBidderInfo() {
    printf("\nAvailable Bidders:\n");
    for (int i = 0; i < bidderCounter; i++) {
        printf("Bidder ID: %d, Name: %s, Balance: $%.2f\n",
            bidders[i].bidderId, bidders[i].bidderName, bidders[i].currentBalance);
    }
}

void initializeAuction() {
    printf("Initializing Auction...\n");
    addItem("Antique Vase", 100.0);
    addItem("Oil Painting", 250.0);
    addItem("Vintage Clock", 150.0);
    addItem("Sculpture", 300.0);
    addItem("Necklace", 75.0);

    addBidder("Alice", 500.0);
    addBidder("Bob", 600.0);
    addBidder("Charlie", 450.0);
    addBidder("Diana", 500.0);
    addBidder("Edward", 300.0);
}

int main() {
    initializeAuction();
    displayItems();
    showBidderInfo();

    // Example bids
    placeBid(0, 0, 120.0); // Alice bids on Antique Vase
    placeBid(1, 1, 275.0); // Bob bids on Oil Painting
    placeBid(0, 2, 130.0); // Charlie bids on Antique Vase
    placeBid(2, 3, 160.0); // Diana bids on Vintage Clock

    // Display updated items after bidding
    displayItems();
    return 0;
}