//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MAX_BIDS 1000
#define MAX_ITEM_NAME 50
#define MAX_BIDDER_NAME 50

typedef struct {
    char itemName[MAX_ITEM_NAME];
    int itemValue;
    int highestBid;
    int highestBidder;
} item;

typedef struct {
    char bidderName[MAX_BIDDER_NAME];
    int bidAmount;
} bidder;

item items[MAX_ITEMS];
bidder bidders[MAX_BIDDERS];
int numItems, numBidders;

void initialize() {
    numItems = 0;
    numBidders = 0;
}

void createItem(char *name, int value) {
    strcpy(items[numItems].itemName, name);
    items[numItems].itemValue = value;
    items[numItems].highestBid = 0;
    items[numItems].highestBidder = -1;
    numItems++;
}

void createBidder(char *name) {
    strcpy(bidders[numBidders].bidderName, name);
    bidders[numBidders].bidAmount = 0;
    numBidders++;
}

void placeBid(int itemIndex, int bidAmount) {
    if (items[itemIndex].highestBid < bidAmount) {
        items[itemIndex].highestBid = bidAmount;
        items[itemIndex].highestBidder = -1;
    }
}

void auction() {
    int i, j;
    for (i = 0; i < numItems; i++) {
        for (j = 0; j < numBidders; j++) {
            if (bidders[j].bidAmount >= items[i].highestBid) {
                items[i].highestBidder = j;
            }
        }
    }
}

void printItems() {
    int i;
    for (i = 0; i < numItems; i++) {
        printf("Item %d: %s\n", i+1, items[i].itemName);
        printf("Highest bid: $%d by bidder %d\n\n", items[i].highestBid, items[i].highestBidder+1);
    }
}

void main() {
    initialize();
    createItem("iPhone X", 1000);
    createItem("MacBook Pro", 2000);
    createBidder("John Doe");
    createBidder("Jane Smith");
    placeBid(0, 500);
    placeBid(1, 1500);
    auction();
    printItems();
}