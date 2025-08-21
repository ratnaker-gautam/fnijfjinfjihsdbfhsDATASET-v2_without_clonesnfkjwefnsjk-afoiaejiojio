//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct Item {
    int id;
    char name[50];
    float startingBid;
    float currentBid;
    int bidCount;
} Item;

typedef struct Bidder {
    int id;
    char name[50];
    float maxBid;
} Bidder;

Item items[100];
Bidder bidders[50];
int itemCount = 0;
int bidderCount = 0;

void setupItems() {
    printf("Setting up auction items...\n");
    strcpy(items[itemCount].name, "Rare Victorian Painting");
    items[itemCount].id = itemCount + 1;
    items[itemCount].startingBid = 1500.00;
    items[itemCount].currentBid = 1500.00;
    items[itemCount].bidCount = 0;
    itemCount++;

    strcpy(items[itemCount].name, "Sherlock Holmes First Edition");
    items[itemCount].id = itemCount + 1;
    items[itemCount].startingBid = 2000.00;
    items[itemCount].currentBid = 2000.00;
    items[itemCount].bidCount = 0;
    itemCount++;

    strcpy(items[itemCount].name, "Antique Pocket Watch");
    items[itemCount].id = itemCount + 1;
    items[itemCount].startingBid = 750.00;
    items[itemCount].currentBid = 750.00;
    items[itemCount].bidCount = 0;
    itemCount++;
}

void displayItems() {
    printf("\nAvailable Items for Auction:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("ID: %d | Item: %s | Current Bid: $%.2f | Starting Bid: $%.2f | Bids Placed: %d\n", 
            items[i].id, items[i].name, items[i].currentBid, items[i].startingBid, items[i].bidCount);
    }
}

void placeBid() {
    int itemId, bidderId;
    float bidAmount;

    printf("Enter Bidder ID (1-%d): ", bidderCount);
    scanf("%d", &bidderId);
    
    if (bidderId < 1 || bidderId > bidderCount) {
        printf("Invalid bidder ID!\n");
        return;
    }

    printf("Enter Item ID to bid on: ");
    scanf("%d", &itemId);
    
    if (itemId < 1 || itemId > itemCount) {
        printf("Invalid item ID!\n");
        return;
    }

    printf("Enter your bid amount: ");
    scanf("%f", &bidAmount);
    
    if (bidAmount <= items[itemId - 1].currentBid) {
        printf("Bid must be higher than the current bid!\n");
        return;
    }
    
    items[itemId - 1].currentBid = bidAmount;
    items[itemId - 1].bidCount++;
    printf("Bid of $%.2f placed on item: %s by %s.\n", bidAmount, items[itemId - 1].name, bidders[bidderId - 1].name);
}

void registerBidder() {
    if (bidderCount >= 50) {
        printf("Maximum number of bidders reached.\n");
        return;
    }
    
    printf("Enter Bidder Name: ");
    scanf("%s", bidders[bidderCount].name);
    bidders[bidderCount].id = bidderCount + 1;
    bidders[bidderCount].maxBid = 0.00;
    bidderCount++;
    printf("Bidder %s registered with ID %d.\n", bidders[bidderCount - 1].name, bidders[bidderCount - 1].id);
}

void auction() {
    setupItems();
    char option;
    
    while (1) {
        printf("\nMenu:\n");
        printf("1. Register Bidder\n");
        printf("2. Display Items\n");
        printf("3. Place Bid\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        scanf(" %c", &option);
        
        switch (option) {
            case '1':
                registerBidder();
                break;
            case '2':
                displayItems();
                break;
            case '3':
                placeBid();
                break;
            case '4':
                printf("Exiting the auction. Thank you!\n");
                exit(0);
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Sherlock Holmes Digital Auction System!\n");
    auction();
    return 0;
}