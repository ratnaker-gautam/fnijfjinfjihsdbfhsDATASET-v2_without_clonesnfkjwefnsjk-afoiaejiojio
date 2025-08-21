//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDDERS 100
#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float highestBid;
} Bidder;

typedef struct {
    char itemName[50];
    float startingPrice;
    Bidder highestBidder;
} AuctionItem;

AuctionItem items[MAX_ITEMS];
int numItems = 0;

void initializeItems() {
    strcpy(items[numItems].itemName, "Vintage Guitar");
    items[numItems].startingPrice = 200.00;
    items[numItems].highestBidder.highestBid = 0;
    numItems++;

    strcpy(items[numItems].itemName, "Antique Vase");
    items[numItems].startingPrice = 150.00;
    items[numItems].highestBidder.highestBid = 0;
    numItems++;

    strcpy(items[numItems].itemName, "Collectible Action Figure");
    items[numItems].startingPrice = 50.00;
    items[numItems].highestBidder.highestBid = 0;
    numItems++;
}

void placeBid(int itemIndex, float amount, const char* bidderName) {
    if (amount <= items[itemIndex].highestBidder.highestBid) {
        printf("Your bid of $%.2f is too low!\n", amount);
        return;
    }
    items[itemIndex].highestBidder.highestBid = amount;
    strcpy(items[itemIndex].highestBidder.name, bidderName);
    printf("Bid placed successfully!\n");
}

void displayAuctionItems() {
    printf("\nAuction Items:\n=================\n");
    for (int i = 0; i < numItems; i++) {
        printf("[%d] %s | Starting Price: $%.2f | Highest Bid: $%.2f (by %s)\n",
                i + 1, items[i].itemName, items[i].startingPrice,
                items[i].highestBidder.highestBid,
                strlen(items[i].highestBidder.name) > 0 ? items[i].highestBidder.name : "No bids");
    }
    printf("=================\n");
}

int main() {
    int choice, itemIndex;
    float bidAmount;
    char bidderName[50];

    initializeItems();

    while (1) {
        printf("\nWelcome to the Digital Auction System!\n");
        printf("1. Place a bid\n");
        printf("2. Display auction items\n");
        printf("3. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAuctionItems();
                printf("Select the item number you wish to bid on: ");
                scanf("%d", &itemIndex);
                itemIndex--; // Adjust for 0-based index
                if(itemIndex < 0 || itemIndex >= numItems) {
                    printf("Invalid item selection!\n");
                    break;
                }
                printf("Enter your name: ");
                scanf("%s", bidderName);
                printf("Enter your bid amount: ");
                scanf("%f", &bidAmount);
                placeBid(itemIndex, bidAmount, bidderName);
                break;
                
            case 2:
                displayAuctionItems();
                break;

            case 3:
                printf("Thank you for using the Digital Auction System! Goodbye!\n");
                exit(0);
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}