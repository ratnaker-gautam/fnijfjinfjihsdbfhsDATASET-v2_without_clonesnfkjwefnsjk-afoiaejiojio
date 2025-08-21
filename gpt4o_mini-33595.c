//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float startingPrice;
    float currentPrice;
    char highestBidder[NAME_LENGTH];
    time_t endTime;
    float bids[MAX_BIDS];
    char bidders[MAX_BIDS][NAME_LENGTH];
    int bidCount;
} Item;

void addItem(Item *item, const char *name, float price, time_t duration) {
    strncpy(item->name, name, NAME_LENGTH);
    item->startingPrice = price;
    item->currentPrice = price;
    item->bidCount = 0;
    strcpy(item->highestBidder, "None");
    item->endTime = time(NULL) + duration;
}

void displayItems(Item items[], int itemCount) {
    printf("\nActive Auction Items:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("Item %d: %s\n", i + 1, items[i].name);
        printf("  Current Price: $%.2f\n", items[i].currentPrice);
        printf("  Highest Bidder: %s\n", items[i].highestBidder);
        printf("  Ending in: %ld seconds\n", items[i].endTime - time(NULL));
    }
}

void placeBid(Item *item, const char *bidderName, float bidAmount) {
    if (bidAmount <= item->currentPrice) {
        printf("Bid must be higher than the current price!\n");
        return;
    }
    
    if (time(NULL) > item->endTime) {
        printf("Cannot place bid, auction has ended!\n");
        return;
    }

    item->currentPrice = bidAmount;
    strcpy(item->highestBidder, bidderName);

    item->bids[item->bidCount] = bidAmount;
    strcpy(item->bidders[item->bidCount], bidderName);
    item->bidCount += 1;

    printf("Bid placed by %s: $%.2f\n", bidderName, bidAmount);
}

void endAuction(Item *item) {
    printf("Auction for %s has ended.\n", item->name);
    printf("Highest Bid: $%.2f by %s\n", item->currentPrice, item->highestBidder);
}

void auction(Item items[], int itemCount) {
    int choice;
    char bidderName[NAME_LENGTH];
    float bidAmount;

    while (1) {
        displayItems(items, itemCount);
        printf("\nEnter the item number to bid (0 to exit): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > itemCount) {
            printf("Invalid selection!\n");
            continue;
        }

        printf("Enter your name: ");
        scanf("%s", bidderName);
        printf("Enter bid amount: $");
        scanf("%f", &bidAmount);
        
        placeBid(&items[choice - 1], bidderName, bidAmount);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int itemCount = 0;

    addItem(&items[itemCount++], "Art Piece A", 100.00, 60);
    addItem(&items[itemCount++], "Sculpture B", 250.00, 120);
    addItem(&items[itemCount++], "Vintage Car C", 5000.00, 180);
    
    auction(items, itemCount);

    // End auctions automatically if time has expired
    time_t currentTime = time(NULL);
    for (int i = 0; i < itemCount; i++) {
        if (currentTime > items[i].endTime) {
            endAuction(&items[i]);
        }
    }

    return 0;
}