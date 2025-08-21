//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50

typedef struct {
    char name[50];
    int bid;
} Bidder;

typedef struct {
    char name[50];
    int price;
    int highestBidder;
} Item;

void initItems(Item items[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "Item ");
        items[i].price = rand() % 1000;
        items[i].highestBidder = -1;
    }
}

void addBidder(Bidder bidders[], int nBidders, char name[]) {
    strcpy(bidders[nBidders].name, name);
    bidders[nBidders].bid = 0;
    nBidders++;
}

void startAuction(Item items[], Bidder bidders[], int nBidders) {
    int itemIndex = 0;
    while (itemIndex < MAX_ITEMS) {
        printf("Auctioning %s\n", items[itemIndex].name);
        int highestBid = items[itemIndex].price;
        int highestBidderIndex = -1;
        for (int i = 0; i < nBidders; i++) {
            if (bidders[i].bid > highestBid) {
                highestBid = bidders[i].bid;
                highestBidderIndex = i;
            }
        }
        if (highestBidderIndex!= -1) {
            items[itemIndex].highestBidder = highestBidderIndex;
            printf("Sold to %s for $%d\n", bidders[highestBidderIndex].name, highestBid);
        } else {
            printf("No bids for %s\n", items[itemIndex].name);
        }
        itemIndex++;
    }
}

int main() {
    Item items[MAX_ITEMS];
    initItems(items);

    Bidder bidders[MAX_BIDDERS];
    int nBidders = 0;

    addBidder(bidders, nBidders, "Alice");
    addBidder(bidders, nBidders, "Bob");
    addBidder(bidders, nBidders, "Charlie");

    startAuction(items, bidders, nBidders);

    return 0;
}