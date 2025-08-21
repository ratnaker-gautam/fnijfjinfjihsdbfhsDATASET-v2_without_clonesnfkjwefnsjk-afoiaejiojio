//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_BIDS 100
#define MAX_USERS 50
#define MAX_ITEM_NAME 100

typedef struct {
    char name[MAX_ITEM_NAME];
    float startingPrice;
    float currentHighestBid;
    char highestBidder[MAX_ITEM_NAME];
    time_t endTime;
    bool isActive;
} AuctionItem;

typedef struct {
    char username[MAX_ITEM_NAME];
    float balance;
} User;

void initAuctionItem(AuctionItem *item, const char *name, float startingPrice, int auctionDuration) {
    strncpy(item->name, name, MAX_ITEM_NAME);
    item->startingPrice = startingPrice;
    item->currentHighestBid = startingPrice;
    item->highestBidder[0] = '\0'; // No bidders yet
    item->endTime = time(NULL) + auctionDuration; // Set expiry time
    item->isActive = true; // Auction is active
}

void initUser(User *user, const char *username, float balance) {
    strncpy(user->username, username, MAX_ITEM_NAME);
    user->balance = balance;
}

void placeBid(AuctionItem *item, User *user, float bid) {
    if (!item->isActive || time(NULL) > item->endTime) {
        printf("Auction for %s has ended!\n", item->name);
        return;
    }
    
    if (bid <= item->currentHighestBid) {
        printf("Bid must be higher than the current highest bid of %.2f.\n", item->currentHighestBid);
        return;
    }
    
    if (user->balance < bid) {
        printf("Insufficient balance. Your balance is %.2f.\n", user->balance);
        return;
    }

    // Update the highest bid and the highest bidder
    item->currentHighestBid = bid;
    strncpy(item->highestBidder, user->username, MAX_ITEM_NAME);
    printf("%s successfully placed a bid of %.2f on %s.\n", user->username, bid, item->name);
}

void endAuction(AuctionItem *item) {
    if (time(NULL) > item->endTime) {
        item->isActive = false;
        if (strlen(item->highestBidder) > 0) {
            printf("Auction for %s has ended. The highest bid was %.2f by %s.\n",
                   item->name, item->currentHighestBid, item->highestBidder);
        } else {
            printf("Auction for %s has ended with no bids.\n", item->name);
        }
    } else {
        printf("Auction for %s is still active.\n", item->name);
    }
}

int main() {
    User users[MAX_USERS];
    AuctionItem items[MAX_BIDS];
    int userCount = 0;
    int itemCount = 0;

    // Initialize users
    initUser(&users[userCount++], "Alice", 100.0);
    initUser(&users[userCount++], "Bob", 150.0);

    // Initialize auction items
    initAuctionItem(&items[itemCount++], "Antique Vase", 50.0, 30); // Auction for 30 seconds
    initAuctionItem(&items[itemCount++], "Vintage Watch", 150.0, 30);

    // Simulate bidding
    placeBid(&items[0], &users[0], 60.0);
    placeBid(&items[1], &users[1], 155.0);
    placeBid(&items[1], &users[0], 160.0);

    // Sleep to simulate auction time passing
    printf("Waiting for auctions to end...\n");
    sleep(35);

    // End auctions and show results
    for (int i = 0; i < itemCount; i++) {
        endAuction(&items[i]);
    }

    return 0;
}