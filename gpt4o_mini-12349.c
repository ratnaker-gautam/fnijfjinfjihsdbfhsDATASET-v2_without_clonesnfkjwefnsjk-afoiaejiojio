//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 5
#define ITEM_NAME_LENGTH 50
#define MAX_BID_AMOUNT 10000

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int currentBid;
    char currentBidder[ITEM_NAME_LENGTH];
} Item;

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int amount;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDDERS];
int itemCount = 0;
int bidderCount = 0;

void initItems();
void displayItems();
void placeBid(char *bidderName, int itemIndex, int bidAmount);
void displayBids();
void showWinner();

int main() {
    char bidderName[ITEM_NAME_LENGTH];
    int itemIndex;
    int bidAmount;
    int exit = 0;

    initItems();

    printf("Welcome to the Digital Auction System!\n");
    
    while (!exit) {
        printf("\n1. Display Items\n2. Place Bid\n3. View Bids\n4. Show Winner\n5. Exit\nChoose an option: ");
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayItems();
                break;
            case 2:
                if (bidderCount < MAX_BIDDERS) {
                    printf("Enter your name: ");
                    scanf("%s", bidderName);
                    printf("Select item to bid on (0 to %d): ", itemCount - 1);
                    scanf("%d", &itemIndex);
                    if (itemIndex < 0 || itemIndex >= itemCount) {
                        printf("Invalid item index!\n");
                        break;
                    }
                    printf("Enter your bid amount: ");
                    scanf("%d", &bidAmount);
                    placeBid(bidderName, itemIndex, bidAmount);
                } else {
                    printf("Maximum number of bidders reached!\n");
                }
                break;
            case 3:
                displayBids();
                break;
            case 4:
                showWinner();
                break;
            case 5:
                exit = 1;
                break;
            default:
                printf("Invalid option! Try again.\n");
        }
    }
    
    printf("Thank you for using the Digital Auction System. Goodbye!\n");
    return 0;
}

void initItems() {
    strncpy(items[0].name, "Vintage Wine", ITEM_NAME_LENGTH);
    items[0].currentBid = 100;
    strncpy(items[0].currentBidder, "None", ITEM_NAME_LENGTH);
    
    strncpy(items[1].name, "Antique Vase", ITEM_NAME_LENGTH);
    items[1].currentBid = 250;
    strncpy(items[1].currentBidder, "None", ITEM_NAME_LENGTH);
    
    strncpy(items[2].name, "Classic Car", ITEM_NAME_LENGTH);
    items[2].currentBid = 5000;
    strncpy(items[2].currentBidder, "None", ITEM_NAME_LENGTH);
    
    strncpy(items[3].name, "Artwork", ITEM_NAME_LENGTH);
    items[3].currentBid = 1000;
    strncpy(items[3].currentBidder, "None", ITEM_NAME_LENGTH);
    
    strncpy(items[4].name, "Rare Stamp", ITEM_NAME_LENGTH);
    items[4].currentBid = 150;
    strncpy(items[4].currentBidder, "None", ITEM_NAME_LENGTH);
    
    itemCount = 5;
}

void displayItems() {
    printf("\nAvailable Items for Auction:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d: %s - Current Bid: $%d (Bidder: %s)\n", i, items[i].name, items[i].currentBid, items[i].currentBidder);
    }
}

void placeBid(char *bidderName, int itemIndex, int bidAmount) {
    if (bidAmount <= items[itemIndex].currentBid) {
        printf("Your bid must be higher than the current bid!\n");
        return;
    }
    
    items[itemIndex].currentBid = bidAmount;
    strncpy(items[itemIndex].currentBidder, bidderName, ITEM_NAME_LENGTH);
    printf("Bid successful! %s currently bids $%d on %s.\n", bidderName, bidAmount, items[itemIndex].name);
    
    // Add the bid to the list of bidders
    strncpy(bids[bidderCount].name, bidderName, ITEM_NAME_LENGTH);
    bids[bidderCount].amount = bidAmount;
    bidderCount++;
}

void displayBids() {
    printf("\nCurrent Bids:\n");
    for (int i = 0; i < bidderCount; i++) {
        printf("%s - Bid: $%d\n", bids[i].name, bids[i].amount);
    }
}

void showWinner() {
    printf("\nAuction Results:\n");
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].currentBidder, "None") != 0) {
            printf("Item: %s - Winner: %s - Final Bid: $%d\n", items[i].name, items[i].currentBidder, items[i].currentBid);
        } else {
            printf("Item: %s - No bids placed.\n", items[i].name);
        }
    }
}