//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float minimumBid;
    float currentBid;
    char highestBidder[MAX_NAME_LENGTH];
} AuctionItem;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float balance;
} Bidder;

AuctionItem items[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int itemCount = 0;
int bidderCount = 0;

void addItem(const char *name, float minimumBid) {
    if (itemCount < MAX_ITEMS) {
        strncpy(items[itemCount].name, name, MAX_NAME_LENGTH);
        items[itemCount].minimumBid = minimumBid;
        items[itemCount].currentBid = minimumBid;
        strncpy(items[itemCount].highestBidder, "None", MAX_NAME_LENGTH);
        itemCount++;
    } else {
        printf("Maximum item count reached.\n");
    }
}

void registerBidder(const char *name, float initialBalance) {
    if (bidderCount < MAX_BIDDERS) {
        strncpy(bidders[bidderCount].name, name, MAX_NAME_LENGTH);
        bidders[bidderCount].balance = initialBalance;
        bidderCount++;
    } else {
        printf("Maximum bidder count reached.\n");
    }
}

void placeBid(const char *bidderName, const char *itemName, float bidAmount) {
    int itemIndex = -1;
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].name, itemName) == 0) {
            itemIndex = i;
            break;
        }
    }
    
    if (itemIndex == -1) {
        printf("Item not found.\n");
        return;
    }

    int bidderIndex = -1;
    for (int i = 0; i < bidderCount; i++) {
        if (strcmp(bidders[i].name, bidderName) == 0) {
            bidderIndex = i;
            break;
        }
    }

    if (bidderIndex == -1) {
        printf("Bidder not found.\n");
        return;
    }

    if (bidAmount <= items[itemIndex].currentBid) {
        printf("Bid must be higher than the current bid of %.2f.\n", items[itemIndex].currentBid);
        return;
    }

    if (bidAmount > bidders[bidderIndex].balance) {
        printf("Bidder does not have enough balance to place the bid.\n");
        return;
    }

    // Update bid and bidder balance
    items[itemIndex].currentBid = bidAmount;
    strncpy(items[itemIndex].highestBidder, bidders[bidderIndex].name, MAX_NAME_LENGTH);
    bidders[bidderIndex].balance -= bidAmount;

    printf("Bid placed successfully!\n");
}

void displayAuctionItems() {
    printf("\nAuction Items:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("Item: %s, Minimum Bid: %.2f, Current Bid: %.2f, Highest Bidder: %s\n",
               items[i].name, items[i].minimumBid, items[i].currentBid,
               items[i].highestBidder);
    }
}

int main() {
    char command[100];
    
    // Sample Data
    registerBidder("Alice", 1000.0);
    registerBidder("Bob", 500.0);

    addItem("Antique Vase", 50.0);
    addItem("Painting", 100.0);

    printf("Welcome to the Digital Auction System!\n");

    while (1) {
        printf("\nEnter command (place_bid, show_items, exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "place_bid") == 0) {
            char bidderName[MAX_NAME_LENGTH];
            char itemName[MAX_NAME_LENGTH];
            float bidAmount;

            printf("Enter bidder name: ");
            scanf("%s", bidderName);
            printf("Enter item name: ");
            scanf("%s", itemName);
            printf("Enter bid amount: ");
            scanf("%f", &bidAmount);

            placeBid(bidderName, itemName, bidAmount);
        } else if (strcmp(command, "show_items") == 0) {
            displayAuctionItems();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the auction system. Goodbye!\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }
    
    return 0;
}