//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_TITLE_LENGTH 50
#define MAX_BIDDER_NAME_LENGTH 50
#define MAX_BIDS 100

typedef struct {
    char title[MAX_ITEM_TITLE_LENGTH];
    float startingPrice;
    int bidCount;
    float highestBid;
    char highestBidder[MAX_BIDDER_NAME_LENGTH];
} AuctionItem;

void initializeAuctionItem(AuctionItem* item, const char* title, float startingPrice);
void placeBid(AuctionItem* item, const char* bidderName, float bidAmount);
void displayAuctionDetails(const AuctionItem* item);
void auctionMenu(AuctionItem* item);

int main() {
    AuctionItem item;
    initializeAuctionItem(&item, "Antique Vase", 100.0);
    auctionMenu(&item);
    return 0;
}

void initializeAuctionItem(AuctionItem* item, const char* title, float startingPrice) {
    strncpy(item->title, title, MAX_ITEM_TITLE_LENGTH);
    item->startingPrice = startingPrice;
    item->bidCount = 0;
    item->highestBid = startingPrice;
    strcpy(item->highestBidder, "No bids yet");
}

void placeBid(AuctionItem* item, const char* bidderName, float bidAmount) {
    if (bidAmount > item->highestBid) {
        item->highestBid = bidAmount;
        strcpy(item->highestBidder, bidderName);
        item->bidCount++;
        printf("Bid placed successfully by %s for $%.2f!\n", bidderName, bidAmount);
    } else {
        printf("Bid amount must be higher than the current highest bid of $%.2f.\n", item->highestBid);
    }
}

void displayAuctionDetails(const AuctionItem* item) {
    printf("\n--- Auction Details ---\n");
    printf("Item Title: %s\n", item->title);
    printf("Starting Price: $%.2f\n", item->startingPrice);
    printf("Current Highest Bid: $%.2f by %s\n", item->highestBid, item->highestBidder);
    printf("Total Bids: %d\n", item->bidCount);
}

void auctionMenu(AuctionItem* item) {
    char choice;
    char bidderName[MAX_BIDDER_NAME_LENGTH];
    float bidAmount;

    do {
        displayAuctionDetails(item);
        printf("\nMenu:\n");
        printf("1. Place a Bid\n");
        printf("2. View Auction Details\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                printf("Enter your name: ");
                scanf("%s", bidderName);
                printf("Enter your bid amount: ");
                scanf("%f", &bidAmount);
                placeBid(item, bidderName, bidAmount);
                break;
            case '2':
                displayAuctionDetails(item);
                break;
            case '3':
                printf("Exiting the auction system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != '3');
}