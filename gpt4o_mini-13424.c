//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_BIDS 10

typedef struct {
    char itemName[50];
    char description[100];
    float startingPrice;
    float currentBid;
    int bidsCount;
    char bids[MAX_BIDS][50];
} AuctionItem;

void displayMenu() {
    printf("\n*********** Digital Auction System ***********\n");
    printf("1. Add New Auction Item\n");
    printf("2. View Auction Items\n");
    printf("3. Place a Bid\n");
    printf("4. Exit\n");
    printf("*********************************************\n");
    printf("Choose an option (1-4): ");
}

void addItem(AuctionItem *items, int *itemCount) {
    if (*itemCount >= MAX_ITEMS) {
        printf("Sorry, the auction is full! Cannot add more items.\n");
        return;
    }
    AuctionItem newItem;
    
    printf("Enter Item Name: ");
    getchar(); // To consume leftover newline
    fgets(newItem.itemName, sizeof(newItem.itemName), stdin);
    newItem.itemName[strcspn(newItem.itemName, "\n")] = 0; // Remove newline

    printf("Enter Item Description: ");
    fgets(newItem.description, sizeof(newItem.description), stdin);
    newItem.description[strcspn(newItem.description, "\n")] = 0; 

    printf("Enter Starting Price: ");
    scanf("%f", &newItem.startingPrice);
    newItem.currentBid = newItem.startingPrice;  // Initialize current bid
    newItem.bidsCount = 0;

    items[*itemCount] = newItem;
    (*itemCount)++;
    printf("Item added successfully!\n");
}

void viewItems(AuctionItem *items, int itemCount) {
    if (itemCount == 0) {
        printf("No items in the auction yet!\n");
        return;
    }
    printf("\n*********** Auction Items ***********\n");
    for (int i = 0; i < itemCount; i++) {
        printf("Item %d: %s\n", i + 1, items[i].itemName);
        printf("Description: %s\n", items[i].description);
        printf("Current Bid: $%.2f\n", items[i].currentBid);
        printf("Number of Bids: %d\n", items[i].bidsCount);
        printf("*************************************\n");
    }
}

void placeBid(AuctionItem *items, int itemCount) {
    int itemIndex;

    printf("Enter item number to bid on: ");
    scanf("%d", &itemIndex);
    
    if (itemIndex < 1 || itemIndex > itemCount) {
        printf("Invalid item number! Please choose a valid item.\n");
        return;
    }

    itemIndex--; // Adjusting to 0-based index

    if (items[itemIndex].bidsCount >= MAX_BIDS) {
        printf("Sorry, this item has reached the maximum number of bids.\n");
        return;
    }

    char bidName[50];
    float bidAmount;

    printf("Enter your name: ");
    getchar(); // To consume newline
    fgets(bidName, sizeof(bidName), stdin);
    bidName[strcspn(bidName, "\n")] = 0; // Remove newline

    printf("Enter your bid amount: ");
    scanf("%f", &bidAmount);

    if (bidAmount <= items[itemIndex].currentBid) {
        printf("Your bid must be higher than the current bid of $%.2f!\n", items[itemIndex].currentBid);
        return;
    }

    items[itemIndex].currentBid = bidAmount;
    strcpy(items[itemIndex].bids[items[itemIndex].bidsCount], bidName);
    items[itemIndex].bidsCount++;

    printf("Bid placed successfully by %s! Current bid is now $%.2f.\n", bidName, bidAmount);
}

int main() {
    AuctionItem items[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addItem(items, &itemCount);
                break;
            case 2:
                viewItems(items, itemCount);
                break;
            case 3:
                placeBid(items, itemCount);
                break;
            case 4:
                printf("Thank you for using the Digital Auction System! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select a number between 1 and 4.\n");
        }
    }
    
    return 0;
}