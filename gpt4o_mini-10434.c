//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDS 10
#define ITEM_NAME_LENGTH 50
#define USER_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float currentBid;
    char highestBidder[USER_NAME_LENGTH];
} Item;

typedef struct {
    char username[USER_NAME_LENGTH];
    float bidAmount;
} Bid;

void initializeItem(Item* item, const char* name) {
    strcpy(item->name, name);
    item->currentBid = 0.0;
    strcpy(item->highestBidder, "No bids yet");
}

void placeBid(Item* item, Bid* bid, const char* username, float bidAmount) {
    if (bidAmount > item->currentBid) {
        item->currentBid = bidAmount;
        strcpy(item->highestBidder, username);
        printf("Bid placed successfully! Current highest bid: %.2f by %s\n", item->currentBid, item->highestBidder);
    } else {
        printf("Bid of %.2f is lower than current highest bid of %.2f.\n", bidAmount, item->currentBid);
    }
}

void displayItem(Item* item) {
    printf("Item: %s\n", item->name);
    printf("Current Bid: %.2f\n", item->currentBid);
    printf("Highest Bidder: %s\n", item->highestBidder);
    printf("==============================\n");
}

int main() {
    Item auctionItem;
    Bid bids[MAX_BIDS];
    char username[USER_NAME_LENGTH];
    float bidAmount;
    int bidCount = 0;

    initializeItem(&auctionItem, "Vintage Vase");

    while (1) {
        displayItem(&auctionItem);

        if (bidCount >= MAX_BIDS) {
            printf("Maximum bids reached. No more bids can be placed.\n");
            break;
        }

        printf("Enter your username (or type 'exit' to quit): ");
        fgets(username, USER_NAME_LENGTH, stdin);
        username[strcspn(username, "\n")] = 0; // Remove the newline character

        if (strcmp(username, "exit") == 0) {
            break;
        }

        printf("Enter your bid amount: ");
        scanf("%f", &bidAmount);
        getchar(); // consume the newline left after entering number

        placeBid(&auctionItem, &bids[bidCount], username, bidAmount);
        bids[bidCount].bidAmount = bidAmount;
        strcpy(bids[bidCount].username, username);
        bidCount++;
    }

    printf("Auction ended. Final Results:\n");
    displayItem(&auctionItem);
    printf("Total bids placed: %d\n", bidCount);

    return 0;
}