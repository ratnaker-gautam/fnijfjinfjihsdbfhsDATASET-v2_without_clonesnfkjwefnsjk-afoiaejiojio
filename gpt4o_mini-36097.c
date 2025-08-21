//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50

typedef struct {
    char name[50];
    float bidAmount;
} Bidder;

typedef struct {
    char itemName[50];
    float startingPrice;
    float currentPrice;
    Bidder bidders[MAX_BIDDERS];
    int bidderCount;
    time_t endTime;
} AuctionItem;

void initializeAuctionItem(AuctionItem *item, const char *name, float price) {
    strcpy(item->itemName, name);
    item->startingPrice = price;
    item->currentPrice = price;
    item->bidderCount = 0;
    item->endTime = time(NULL) + 300; // auction lasts for 5 minutes
}

void displayAuctionItem(const AuctionItem *item) {
    printf("\nItem: %s\nStarting Price: $%.2f\nCurrent Price: $%.2f\n",
           item->itemName, item->startingPrice, item->currentPrice);
    printf("Bids:\n");
    for (int i = 0; i < item->bidderCount; i++) {
        printf("%s bid $%.2f\n", item->bidders[i].name, item->bidders[i].bidAmount);
    }
}

void placeBid(AuctionItem *item, const char *bidderName, float bidAmount) {
    if (time(NULL) > item->endTime) {
        printf("Auction for %s has already ended!\n", item->itemName);
        return;
    }

    if (bidAmount <= item->currentPrice) {
        printf("Bid must be higher than the current price of $%.2f\n", item->currentPrice);
        return;
    }

    strcpy(item->bidders[item->bidderCount].name, bidderName);
    item->bidders[item->bidderCount].bidAmount = bidAmount;
    item->bidderCount++;
    item->currentPrice = bidAmount;
    printf("Bid placed successfully by %s of $%.2f\n", bidderName, bidAmount);
}

void displayWinner(const AuctionItem *item) {
    if (item->bidderCount > 0) {
        printf("\nThe winner of %s is %s with a bid of $%.2f\n",
               item->itemName, item->bidders[item->bidderCount - 1].name,
               item->bidders[item->bidderCount - 1].bidAmount);
    } else {
        printf("No bids were placed for %s.\n", item->itemName);
    }
}

int main() {
    AuctionItem auctionItems[MAX_ITEMS];
    int itemCount = 0;

    // Sample auction items initialization
    initializeAuctionItem(&auctionItems[itemCount++], "Vintage Vase", 50.0);
    initializeAuctionItem(&auctionItems[itemCount++], "Antique Clock", 100.0);
    
    char bidderName[50];
    float bidAmount;
    
    while (1) {
        printf("\n----- Digital Auction System -----\n");
        for (int i = 0; i < itemCount; i++) {
            displayAuctionItem(&auctionItems[i]);
        }
        
        printf("\nEnter your name (or 'exit' to quit): ");
        fgets(bidderName, sizeof(bidderName), stdin);
        bidderName[strcspn(bidderName, "\n")] = 0; // Remove newline
        
        if (strcmp(bidderName, "exit") == 0) {
            printf("Thank you for participating in the auction!\n");
            break;
        }
        
        printf("Enter the item name to bid on: ");
        char itemName[50];
        fgets(itemName, sizeof(itemName), stdin);
        itemName[strcspn(itemName, "\n")] = 0; // Remove newline

        AuctionItem *selectedItem = NULL;
        for (int i = 0; i < itemCount; i++) {
            if (strcmp(auctionItems[i].itemName, itemName) == 0) {
                selectedItem = &auctionItems[i];
                break;
            }
        }

        if (selectedItem == NULL) {
            printf("Item %s not found!\n", itemName);
            continue;
        }

        printf("Enter your bid amount: $");
        scanf("%f", &bidAmount);
        while(getchar() != '\n'); // clearing input buffer

        placeBid(selectedItem, bidderName, bidAmount);

        // Handle auction end
        if (time(NULL) > selectedItem->endTime) {
            displayWinner(selectedItem);
            selectedItem->endTime = 0; // Mark as ended
            printf("The auction for %s has ended.\n", selectedItem->itemName);
        }
    }
    
    return 0;
}