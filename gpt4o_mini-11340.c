//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 100
#define MAX_BIDS 100
#define MAX_NAME_LENGTH 50
#define MAX_ITEM_LENGTH 100

typedef struct {
    char bidder[MAX_NAME_LENGTH];
    float amount;
} Bid;

typedef struct {
    char item[MAX_ITEM_LENGTH];
    float startingPrice;
    Bid bids[MAX_BIDS];
    int bidCount;
    float highestBid;
    char highestBidder[MAX_NAME_LENGTH];
} Auction;

Auction auctions[MAX_AUCTIONS];
int auctionCount = 0;

void createAuction() {
    if (auctionCount >= MAX_AUCTIONS) {
        printf("Max auctions reached.\n");
        return;
    }

    Auction newAuction;
    printf("Enter item name: ");
    scanf("%s", newAuction.item);

    printf("Enter starting price: ");
    scanf("%f", &newAuction.startingPrice);

    newAuction.bidCount = 0;
    newAuction.highestBid = newAuction.startingPrice;
    strcpy(newAuction.highestBidder, "No bids yet");

    auctions[auctionCount++] = newAuction;
    printf("Auction for '%s' created with starting price %.2f.\n", newAuction.item, newAuction.startingPrice);
}

void placeBid() {
    int auctionIndex;
    printf("Enter auction index (0 to %d): ", auctionCount - 1);
    scanf("%d", &auctionIndex);

    if (auctionIndex < 0 || auctionIndex >= auctionCount) {
        printf("Invalid auction index.\n");
        return;
    }

    Auction *currentAuction = &auctions[auctionIndex];
    Bid newBid;

    printf("Enter your name: ");
    scanf("%s", newBid.bidder);

    printf("Enter your bid amount: ");
    scanf("%f", &newBid.amount);

    if (newBid.amount <= currentAuction->highestBid) {
        printf("Bid must be higher than the current highest bid of %.2f.\n", currentAuction->highestBid);
        return;
    }

    currentAuction->bids[currentAuction->bidCount++] = newBid;
    currentAuction->highestBid = newBid.amount;
    strcpy(currentAuction->highestBidder, newBid.bidder);

    printf("Bid of %.2f placed by %s on auction for '%s'.\n", newBid.amount, newBid.bidder, currentAuction->item);
}

void viewAuction() {
    int auctionIndex;
    printf("Enter auction index (0 to %d): ", auctionCount - 1);
    scanf("%d", &auctionIndex);

    if (auctionIndex < 0 || auctionIndex >= auctionCount) {
        printf("Invalid auction index.\n");
        return;
    }

    Auction currentAuction = auctions[auctionIndex];
    printf("Auction for: %s\n", currentAuction.item);
    printf("Starting Price: %.2f\n", currentAuction.startingPrice);
    printf("Current Highest Bid: %.2f by %s\n", currentAuction.highestBid, currentAuction.highestBidder);
    
    if (currentAuction.bidCount > 0) {
        printf("Bids:\n");
        for (int i = 0; i < currentAuction.bidCount; i++) {
            printf("Bidder: %s | Amount: %.2f\n", currentAuction.bids[i].bidder, currentAuction.bids[i].amount);
        }
    } else {
        printf("No bids placed yet.\n");
    }
}

void showMenu() {
    printf("Digital Auction System\n");
    printf("1. Create Auction\n");
    printf("2. Place Bid\n");
    printf("3. View Auction\n");
    printf("4. Exit\n");
}

int main() {
    int choice;

    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAuction();
                break;
            case 2:
                placeBid();
                break;
            case 3:
                viewAuction();
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}