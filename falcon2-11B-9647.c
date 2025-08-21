//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    int itemID;
    int currentBid;
    int bidIncrements;
    char bidder[100];
} AuctionItem;

typedef struct {
    AuctionItem items[100];
    int numItems;
    int currentItem;
    int maxBid;
} Auction;

int main() {
    Auction auction;
    int choice, numItems, numBids, bid;

    srand(time(NULL));

    printf("Welcome to the Shocking Digital Auction System!\n");
    printf("Please enter the number of items to auction:\n");
    scanf("%d", &numItems);

    auction.numItems = numItems;
    auction.currentItem = 0;
    auction.maxBid = 0;

    for (int i = 0; i < numItems; i++) {
        auction.items[i].itemID = i + 1;
        auction.items[i].currentBid = 0;
        auction.items[i].bidIncrements = 100;
        strcpy(auction.items[i].bidder, "Unsold");
    }

    while (1) {
        printf("Main Menu:\n");
        printf("1. View Items\n");
        printf("2. Place Bid\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                viewItems(&auction);
                break;
            case 2:
                placeBid(&auction);
                break;
            case 3:
                exit(0);
                break;
            default:
                printf("Invalid choice!\n");
                break;
        }
    }

    return 0;
}

void viewItems(Auction* auction) {
    printf("Here are the items currently up for auction:\n");
    for (int i = 0; i < auction->numItems; i++) {
        printf("%d. Item %d: %s\n", i + 1, auction->items[i].itemID, auction->items[i].bidder);
    }
}

void placeBid(Auction* auction) {
    int itemID;

    printf("Please enter the item number you wish to bid on:\n");
    scanf("%d", &itemID);

    if (itemID <= auction->numItems && itemID > auction->currentItem) {
        auction->currentItem = itemID;
        bidIncrements(auction);
    } else {
        printf("Invalid item number!\n");
    }
}

void bidIncrements(Auction* auction) {
    int bid;
    char bidder[100];

    printf("Please enter your bid amount (in dollars): ");
    scanf("%d", &bid);

    if (bid >= auction->items[auction->currentItem].currentBid && bid > auction->maxBid) {
        auction->items[auction->currentItem].currentBid = bid;
        strcpy(auction->items[auction->currentItem].bidder, "Bidder");
        auction->maxBid = bid;
    } else {
        printf("Bid must be greater than or equal to the current bid amount!\n");
    }
}