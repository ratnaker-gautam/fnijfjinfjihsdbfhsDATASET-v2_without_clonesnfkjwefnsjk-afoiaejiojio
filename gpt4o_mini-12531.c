//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_BID_HISTORY 10

typedef struct {
    char itemName[50];
    double currentBid;
    char highestBidder[50];
    int bidCount;
    double bidHistory[MAX_BID_HISTORY];
    char bidderHistory[MAX_BID_HISTORY][50];
} AuctionItem;

void displayItems(AuctionItem items[], int count);
void placeBid(AuctionItem *item);
void addItem(AuctionItem items[], int *itemCount);
void displayItemDetails(AuctionItem item);

int main() {
    AuctionItem auctionItems[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    printf("🎉 Welcome to the Digital Auction System! 🎉\n");

    do {
        printf("\nMenu:\n");
        printf("1. Add Auction Item\n");
        printf("2. Display Auction Items\n");
        printf("3. Place a Bid\n");
        printf("4. Show Item Details\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addItem(auctionItems, &itemCount);
                break;
            case 2:
                displayItems(auctionItems, itemCount);
                break;
            case 3: {
                int itemIndex;
                printf("Enter the item index to place a bid (0 to %d): ", itemCount - 1);
                scanf("%d", &itemIndex);
                if (itemIndex >= 0 && itemIndex < itemCount) {
                    placeBid(&auctionItems[itemIndex]);
                } else {
                    printf("❌ Invalid item index! Please try again.\n");
                }
                break;
            }
            case 4: {
                int itemIndex;
                printf("Enter the item index to view details (0 to %d): ", itemCount - 1);
                scanf("%d", &itemIndex);
                if (itemIndex >= 0 && itemIndex < itemCount) {
                    displayItemDetails(auctionItems[itemIndex]);
                } else {
                    printf("❌ Invalid item index! Please try again.\n");
                }
                break;
            }
            case 5:
                printf("🌟 Thank you for using the Digital Auction System! Goodbye! 🌟\n");
                break;
            default:
                printf("❌ Invalid choice! Please select a valid option.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void addItem(AuctionItem items[], int *itemCount) {
    if (*itemCount >= MAX_ITEMS) {
        printf("🚫 Cannot add more items. Maximum auction items reached.\n");
        return;
    }

    AuctionItem newItem;
    printf("Enter item name: ");
    getchar(); // consume the leftover newline
    fgets(newItem.itemName, sizeof(newItem.itemName), stdin);
    strtok(newItem.itemName, "\n"); // remove newline character
    newItem.currentBid = 0.0;
    newItem.bidCount = 0;
    strcpy(newItem.highestBidder, "No bids yet");

    items[*itemCount] = newItem;
    (*itemCount)++;
    printf("🎉 Item '%s' added successfully! 🎉\n", newItem.itemName);
}

void displayItems(AuctionItem items[], int count) {
    if (count == 0) {
        printf("🚫 No items available for auction! 🚫\n");
        return;
    }

    printf("\n📦 Auction Items 📦\n");
    for (int i = 0; i < count; i++) {
        printf("Item %d: %s | Current Bid: $%.2f | Highest Bidder: %s\n", 
            i, items[i].itemName, items[i].currentBid, items[i].highestBidder);
    }
}

void placeBid(AuctionItem *item) {
    double newBid;
    char bidderName[50];

    printf("Your current bid is: $%.2f\n", item->currentBid);
    printf("Enter your bid amount: $");
    scanf("%lf", &newBid);

    if (newBid <= item->currentBid) {
        printf("❌ Your bid must be higher than the current bid! Try again.\n");
        return;
    }

    printf("Enter your name: ");
    getchar(); // consume the leftover newline
    fgets(bidderName, sizeof(bidderName), stdin);
    strtok(bidderName, "\n"); // remove newline character

    // Update bid details
    item->currentBid = newBid;
    strcpy(item->highestBidder, bidderName);
    item->bidHistory[item->bidCount] = newBid;
    strcpy(item->bidderHistory[item->bidCount], bidderName);
    item->bidCount++;

    printf("🎉 Congrats %s! You've placed a new bid of $%.2f on '%s'! 🎉\n", bidderName, newBid, item->itemName);
}

void displayItemDetails(AuctionItem item) {
    printf("\n🎈 Item Details 🎈\n");
    printf("Item Name: %s\n", item.itemName);
    printf("Current Bid: $%.2f\n", item.currentBid);
    printf("Highest Bidder: %s\n", item.highestBidder);
    
    if (item.bidCount == 0) {
        printf("No bids placed yet.\n");
    } else {
        printf("Bid History:\n");
        for (int i = 0; i < item.bidCount; i++) {
            printf("Bidder: %s | Bid: $%.2f\n", item.bidderHistory[i], item.bidHistory[i]);
        }
    }
}