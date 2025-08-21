//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define ITEM_NAME_LEN 50
#define MAX_BID_HISTORY 10

typedef struct {
    char name[ITEM_NAME_LEN];
    float currentBid;
    int bidCount;
    char bidHistory[MAX_BID_HISTORY][ITEM_NAME_LEN];
} AuctionItem;

typedef struct {
    char name[ITEM_NAME_LEN];
    float bidAmount;
} Bidder;

void initializeAuctionItem(AuctionItem *item, const char *name) {
    strcpy(item->name, name);
    item->currentBid = 0.0;
    item->bidCount = 0;
}

void placeBid(AuctionItem *item, Bidder *bidder, float bidAmount) {
    if (bidAmount > item->currentBid) {
        item->currentBid = bidAmount;
        strcpy(item->bidHistory[item->bidCount % MAX_BID_HISTORY], bidder->name);
        item->bidCount++;
        printf("%s placed a bid of %.2f on %s\n", bidder->name, bidAmount, item->name);
    } else {
        printf("Bid of %.2f is too low for item %s (current bid: %.2f)\n", bidAmount, item->name, item->currentBid);
    }
}

void displayCurrentBid(AuctionItem *item) {
    printf("Current bid for %s: %.2f\n", item->name, item->currentBid);
}

void displayBidHistory(AuctionItem *item) {
    printf("Bid history for %s:\n", item->name);
    for (int i = 0; i < item->bidCount && i < MAX_BID_HISTORY; i++) {
        printf("%d. %s\n", i + 1, item->bidHistory[i]);
    }
}

float getBid() {
    float bid;
    printf("Enter your bid amount: ");
    scanf("%f", &bid);
    return bid;
}

int main() {
    AuctionItem items[MAX_ITEMS];
    Bidder bidders[MAX_BIDDERS];
    int itemCount = 0, bidderCount = 0;
    char command[20];
    srand(time(NULL));

    // Initial setup
    initializeAuctionItem(&items[itemCount++], "Vintage Guitar");
    initializeAuctionItem(&items[itemCount++], "Rare Coin");
    initializeAuctionItem(&items[itemCount++], "Antique Vase");

    // Sample bidders
    strcpy(bidders[bidderCount++].name, "Alice");
    strcpy(bidders[bidderCount++].name, "Bob");
    strcpy(bidders[bidderCount++].name, "Charlie");

    while (1) {
        printf("\nAvailable Commands: PLACE, DISPLAY, HISTORY, EXIT\n");
        printf("Enter your command: ");
        scanf("%s", command);

        if (strcmp(command, "PLACE") == 0) {
            char itemName[ITEM_NAME_LEN], bidderName[ITEM_NAME_LEN];
            float bidAmount;

            printf("Enter the item name: ");
            scanf("%s", itemName);
            printf("Enter your name: ");
            scanf("%s", bidderName);

            // Find the corresponding item
            for (int i = 0; i < itemCount; i++) {
                if (strcmp(items[i].name, itemName) == 0) {
                    printf("Found item: %s\n", items[i].name);
                    bidAmount = getBid();
                    placeBid(&items[i], &bidders[0], bidAmount); // Assume only one bidder for simplicity
                    break;
                }
            }
        } else if (strcmp(command, "DISPLAY") == 0) {
            char itemName[ITEM_NAME_LEN];
            printf("Enter the item name: ");
            scanf("%s", itemName);

            // Find the corresponding item to display
            for (int i = 0; i < itemCount; i++) {
                if (strcmp(items[i].name, itemName) == 0) {
                    displayCurrentBid(&items[i]);
                    break;
                }
            }
        } else if (strcmp(command, "HISTORY") == 0) {
            char itemName[ITEM_NAME_LEN];
            printf("Enter the item name: ");
            scanf("%s", itemName);

            // Find the corresponding item to display the bid history
            for (int i = 0; i < itemCount; i++) {
                if (strcmp(items[i].name, itemName) == 0) {
                    displayBidHistory(&items[i]);
                    break;
                }
            }
        } else if (strcmp(command, "EXIT") == 0) {
            printf("Exiting auction system. Goodbye!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }
    return 0;
}