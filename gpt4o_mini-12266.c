//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_USERS 100
#define MAX_ITEMS 100
#define MAX_BIDS 100

typedef struct {
    char name[50];
    float balance;
} User;

typedef struct {
    char title[100];
    char description[256];
    float startingPrice;
    float highestBid;
    User *highestBidder;
    time_t endTime;
    int isActive;
} Item;

typedef struct {
    User users[MAX_USERS];
    Item items[MAX_ITEMS];
    int userCount;
    int itemCount;
} AuctionSystem;

void initializeAuctionSystem(AuctionSystem *system) {
    system->userCount = 0;
    system->itemCount = 0;
}

void addUser(AuctionSystem *system, const char *name, float balance) {
    if (system->userCount < MAX_USERS) {
        strcpy(system->users[system->userCount].name, name);
        system->users[system->userCount].balance = balance;
        system->userCount++;
    } else {
        printf("Maximum user limit reached.\n");
    }
}

void addItem(AuctionSystem *system, const char *title, const char *description, float startingPrice, int duration) {
    if (system->itemCount < MAX_ITEMS) {
        strcpy(system->items[system->itemCount].title, title);
        strcpy(system->items[system->itemCount].description, description);
        system->items[system->itemCount].startingPrice = startingPrice;
        system->items[system->itemCount].highestBid = startingPrice;
        system->items[system->itemCount].highestBidder = NULL;
        system->items[system->itemCount].endTime = time(NULL) + duration;
        system->items[system->itemCount].isActive = 1;
        system->itemCount++;
    } else {
        printf("Maximum item limit reached.\n");
    }
}

void displayItems(AuctionSystem *system) {
    printf("\n---- Active Auctions ----\n");
    for (int i = 0; i < system->itemCount; i++) {
        Item *item = &system->items[i];
        if (item->isActive) {
            printf("Item %d: %s\n", i + 1, item->title);
            printf("  Description: %s\n", item->description);
            printf("  Starting Price: $%.2f\n", item->startingPrice);
            printf("  Highest Bid: $%.2f\n", item->highestBid);
            if (item->highestBidder != NULL) {
                printf("  Highest Bidder: %s\n", item->highestBidder->name);
            }
            printf("  Auction Ends At: %s", ctime(&item->endTime));
            printf("\n");
        }
    }
}

void placeBid(AuctionSystem *system, int itemIndex, int userIndex, float bidAmount) {
    Item *item = &system->items[itemIndex];
    User *user = &system->users[userIndex];

    if (!item->isActive) {
        printf("This auction has ended.\n");
        return;
    }

    if (bidAmount <= item->highestBid) {
        printf("Your bid must be higher than the current highest bid.\n");
        return;
    }

    if (bidAmount > user->balance) {
        printf("You do not have enough balance to place this bid.\n");
        return;
    }

    // Update bid and user balance
    user->balance -= bidAmount;
    item->highestBid = bidAmount;
    item->highestBidder = user;

    printf("Bid placed successfully!\n");
}

void endAuction(AuctionSystem *system, int itemIndex) {
    Item *item = &system->items[itemIndex];
    if (item->isActive && time(NULL) > item->endTime) {
        item->isActive = 0;
        if (item->highestBidder != NULL) {
            printf("Auction for item '%s' has ended. Sold to %s for $%.2f!\n",
                   item->title, item->highestBidder->name, item->highestBid);
        } else {
            printf("Auction for item '%s' has ended. No bids placed.\n", item->title);
        }
    }
}

void runAuction(AuctionSystem *system) {
    while (1) {
        displayItems(system);
        for (int i = 0; i < system->itemCount; i++) {
            endAuction(system, i);
        }
        sleep(5); // Check every 5 seconds
    }
}

int main() {
    AuctionSystem system;
    initializeAuctionSystem(&system);

    addUser(&system, "Alice", 500.00);
    addUser(&system, "Bob", 300.00);
    addUser(&system, "Charlie", 1000.00);

    addItem(&system, "Vintage Guitar", "A beautiful vintage guitar.", 200.00, 30);
    addItem(&system, "Antique Vase", "A rare antique vase.", 150.00, 30);

    // Start the auction loop in a separate thread or process
    runAuction(&system);

    // Sample bids
    placeBid(&system, 0, 0, 250.00); 
    placeBid(&system, 0, 1, 300.00);
    placeBid(&system, 1, 2, 200.00);

    return 0;
}