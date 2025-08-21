//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDDERS 100
#define MAX_ITEM_NAME 50
#define MAX_BID_HISTORY 100

typedef struct {
    char name[MAX_ITEM_NAME];
    float currentBid;
    int bidCount;
    char bidHistory[MAX_BID_HISTORY][MAX_ITEM_NAME];
} AuctionItem;

typedef struct {
    char name[MAX_ITEM_NAME];
    float maxBid;
} Bidder;

AuctionItem auctionItem;
Bidder bidders[MAX_BIDDERS];
int bidderCount = 0;

void initializeAuctionItem() {
    strcpy(auctionItem.name, "Artwork Painting");
    auctionItem.currentBid = 0.0;
    auctionItem.bidCount = 0;
}

void registerBidder() {
    if (bidderCount >= MAX_BIDDERS) {
        printf("Maximum number of bidders reached!\n");
        return;
    }
    printf("Enter bidder name: ");
    scanf("%s", bidders[bidderCount].name);
    bidders[bidderCount].maxBid = 0.0;
    bidderCount++;
    printf("Bidder %s registered successfully!\n", bidders[bidderCount-1].name);
}

void placeBid() {
    char name[MAX_ITEM_NAME];
    float bidAmount;

    printf("Enter your name: ");
    scanf("%s", name);
    printf("Enter your bid amount: ");
    scanf("%f", &bidAmount);

    for (int i = 0; i < bidderCount; i++) {
        if (strcmp(bidders[i].name, name) == 0) {
            if (bidAmount > auctionItem.currentBid) {
                auctionItem.currentBid = bidAmount;
                strcpy(auctionItem.bidHistory[auctionItem.bidCount], name);
                auctionItem.bidCount++;
                bidders[i].maxBid = bidAmount;
                printf("Bid of %.2f placed successfully by %s!\n", bidAmount, name);
                return;
            } else {
                printf("Bid must be greater than current bid of %.2f!\n", auctionItem.currentBid);
                return;
            }
        }
    }
    printf("Bidder not registered. Please register first.\n");
}

void viewCurrentBid() {
    printf("Current bid for %s: %.2f\n", auctionItem.name, auctionItem.currentBid);
    printf("Bid History:\n");
    
    for (int i = 0; i < auctionItem.bidCount; i++) {
        printf("Bidder: %s\n", auctionItem.bidHistory[i]);
    }
}

void auctionMenu() {
    int choice;

    do {
        printf("\nDigital Auction System\n");
        printf("1. Register Bidder\n");
        printf("2. Place Bid\n");
        printf("3. View Current Bid\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerBidder();
                break;
            case 2:
                placeBid();
                break;
            case 3:
                viewCurrentBid();
                break;
            case 4:
                printf("Exiting the auction system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    initializeAuctionItem();
    auctionMenu();
    return 0;
}