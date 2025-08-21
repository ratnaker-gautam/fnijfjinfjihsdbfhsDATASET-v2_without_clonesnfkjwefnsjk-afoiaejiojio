//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define MAX_BIDS 200

typedef struct {
    char name[50];
    int bid;
} Bidder;

typedef struct {
    char name[50];
    int price;
} Item;

Bidder bidders[MAX_BIDDERS];
Item items[MAX_ITEMS];
int numBidders = 0;
int numItems = 0;

void addBidder(char* name) {
    strcpy(bidders[numBidders].name, name);
    bidders[numBidders].bid = 0;
    numBidders++;
}

void addItem(char* name, int price) {
    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    numItems++;
}

void displayItems() {
    printf("Items:\n");
    for(int i=0; i<numItems; i++) {
        printf("%s - $%d\n", items[i].name, items[i].price);
    }
}

void bidOnItem(int bidderId, int itemId, int amount) {
    if(bidderId >= 0 && bidderId < numBidders && itemId >= 0 && itemId < numItems) {
        if(amount > bidders[bidderId].bid) {
            bidders[bidderId].bid = amount;
            items[itemId].price = amount;
        }
    }
}

void displayBids(int itemId) {
    printf("Bids for %s:\n", items[itemId].name);
    for(int i=0; i<numBidders; i++) {
        if(bidders[i].bid > 0 && bidders[i].bid == items[itemId].price) {
            printf("%s - $%d\n", bidders[i].name, items[itemId].price);
        }
    }
}

int main() {
    addBidder("Alice");
    addBidder("Bob");
    addBidder("Charlie");

    addItem("Laptop", 500);
    addItem("Phone", 200);
    addItem("Tablet", 300);

    displayItems();

    bidOnItem(0, 0, 600);

    displayBids(0);

    return 0;
}