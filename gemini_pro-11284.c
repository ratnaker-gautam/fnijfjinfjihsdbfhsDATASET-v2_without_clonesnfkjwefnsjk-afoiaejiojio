//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    char name[50];
    int price;
} Item;

typedef struct {
    char name[50];
    int bid;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int numItems = 0;
int numBids = 0;

void addItem(char *name, int price) {
    if (numItems < MAX_ITEMS) {
        strcpy(items[numItems].name, name);
        items[numItems].price = price;
        numItems++;
    } else {
        printf("Error: Too many items in the auction.\n");
    }
}

void addBid(char *name, int bid) {
    if (numBids < MAX_BIDS) {
        strcpy(bids[numBids].name, name);
        bids[numBids].bid = bid;
        numBids++;
    } else {
        printf("Error: Too many bids in the auction.\n");
    }
}

void printItems() {
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - $%d\n", i + 1, items[i].name, items[i].price);
    }
}

void printBids() {
    for (int i = 0; i < numBids; i++) {
        printf("%s: $%d\n", bids[i].name, bids[i].bid);
    }
}

void startAuction() {
    int itemNum;
    int bid;
    
    while (1) {
        printf("Enter the item number (1-%d) you want to bid on (0 to exit): ", numItems);
        scanf("%d", &itemNum);
        if (itemNum == 0) {
            break;
        } else if (itemNum < 1 || itemNum > numItems) {
            printf("Error: Invalid item number.\n");
        } else {
            printf("Enter your bid: ");
            scanf("%d", &bid);
            addBid("Bidder", bid);
        }
    }
}

void endAuction() {
    int highestBid = 0;
    char highestBidder[50];
    
    for (int i = 0; i < numBids; i++) {
        if (bids[i].bid > highestBid) {
            highestBid = bids[i].bid;
            strcpy(highestBidder, bids[i].name);
        }
    }
    
    printf("The highest bid was $%d from %s.\n", highestBid, highestBidder);
}

int main(int argc, char **argv) {
    // Create some items to auction.
    addItem("iPhone 13", 999);
    addItem("MacBook Pro", 1999);
    addItem("iPad Pro", 799);
    addItem("Apple Watch", 399);
    addItem("AirPods Pro", 249);
    
    // Print the items to the console.
    printf("Items in the auction:\n");
    printItems();
    
    // Get bids on the items.
    startAuction();
    
    // End the auction.
    endAuction();
    
    return 0;
}