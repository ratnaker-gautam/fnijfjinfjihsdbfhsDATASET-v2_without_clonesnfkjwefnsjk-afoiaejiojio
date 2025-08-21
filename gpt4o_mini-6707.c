//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 10
#define BUFFER_SIZE 256

typedef struct {
    char name[BUFFER_SIZE];
    int bid;
} Bidder;

typedef struct {
    char itemName[BUFFER_SIZE];
    int startingPrice;
    Bidder bidders[MAX_BIDDERS];
    int bidCount;
} AuctionItem;

void initializeAuctionItem(AuctionItem *item, const char *name, int price) {
    strcpy(item->itemName, name);
    item->startingPrice = price;
    item->bidCount = 0;
}

void displayAuctionItem(const AuctionItem *item) {
    printf("\nItem: %s\nStarting Price: %d\n", item->itemName, item->startingPrice);
    if (item->bidCount > 0) {
        printf("Bids:\n");
        for (int i = 0; i < item->bidCount; i++) {
            printf("  %d. %s: %d\n", i + 1, item->bidders[i].name, item->bidders[i].bid);
        }
    } else {
        printf("No bids placed yet.\n");
    }
}

int placeBid(AuctionItem *item, const char *bidderName, int bidAmount) {
    // Validate bid amount
    if (bidAmount <= item->startingPrice) {
        printf("Bid amount must be higher than starting price of %d.\n", item->startingPrice);
        return -1;
    }
    if (item->bidCount >= MAX_BIDDERS) {
        printf("Max bidders reached, cannot accept more bids.\n");
        return -1;
    }
    
    // Check if the new bid is higher than the previous highest bid
    int highestBid = item->bidCount > 0 ? item->bidders[item->bidCount - 1].bid : item->startingPrice;
    if (bidAmount <= highestBid) {
        printf("Bid must be higher than the current highest of %d.\n", highestBid);
        return -1;
    }

    // Place the bid
    Bidder newBidder;
    strcpy(newBidder.name, bidderName);
    newBidder.bid = bidAmount;

    item->bidders[item->bidCount++] = newBidder;
    printf("Bid accepted from %s: %d\n", bidderName, bidAmount);
    return 0;
}

void concludeAuction(AuctionItem *item) {
    if (item->bidCount == 0) {
        printf("No bids received. Auction for %s ended with no winner.\n", item->itemName);
        return;
    }

    Bidder winner = item->bidders[item->bidCount - 1];
    printf("Auction for %s concluded. Winner: %s with a bid of %d.\n", item->itemName, winner.name, winner.bid);
}

int main() {
    AuctionItem items[MAX_ITEMS];
    int itemCount = 0;
    char command[BUFFER_SIZE];

    printf("Welcome to the Mind-Bending Digital Auction System!\n");
    srand(time(NULL));

    // Adding items to the auction
    initializeAuctionItem(&items[itemCount++], "Rare Painting", 100);
    initializeAuctionItem(&items[itemCount++], "Vintage Car", 50000);
    initializeAuctionItem(&items[itemCount++], "Antique Vase", 300);
    
    while (1) {
        printf("\nCommands: [view, bid, end, exit]\n");
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0;  // Strip newline character

        if (strcmp(command, "view") == 0) {
            for (int i = 0; i < itemCount; i++) {
                displayAuctionItem(&items[i]);
            }
        } else if (strncmp(command, "bid", 3) == 0) {
            char bidderName[BUFFER_SIZE];
            int bidAmount;
            printf("Enter bidder name: ");
            fgets(bidderName, BUFFER_SIZE, stdin);
            bidderName[strcspn(bidderName, "\n")] = 0;  // Strip newline character

            printf("Enter bid amount: ");
            scanf("%d", &bidAmount);
            getchar(); // Consume newline left by scanf

            // Assuming a simple first item for bidding
            placeBid(&items[0], bidderName, bidAmount);
        } else if (strcmp(command, "end") == 0) {
            concludeAuction(&items[0]);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the auction. Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Try again.\n");
        }
    }
    return 0;
}