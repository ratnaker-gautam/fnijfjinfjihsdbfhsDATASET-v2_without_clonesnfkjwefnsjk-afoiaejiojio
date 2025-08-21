//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_USERS 100

typedef struct {
    char name[50];
    int userID;
    int highestBid;
} User;

typedef struct {
    char name[100];
    int itemID;
    int startingPrice;
    int currentPrice;
    User highestBidder;
} Item;

void createUser(User *user, char *name, int userID) {
    strcpy(user->name, name);
    user->userID = userID;
    user->highestBid = 0;
}

void createItem(Item *item, char *name, int itemID, int startingPrice) {
    strcpy(item->name, name);
    item->itemID = itemID;
    item->startingPrice = startingPrice;
    item->currentPrice = startingPrice;
    item->highestBidder.userID = -1;
    item->highestBidder.highestBid = 0;
}

void bidOnItem(Item *item, User *user, int bidAmount) {
    if (item->currentPrice < bidAmount && user->highestBid < bidAmount) {
        user->highestBid = bidAmount;
        item->currentPrice = bidAmount;
        item->highestBidder = *user;
    }
}

void displayItems(Item *items, int numItems) {
    printf("Auction Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - Current Price: $%d - Highest Bidder: %s\n", i+1, items[i].name, items[i].currentPrice, items[i].highestBidder.name);
    }
}

void main() {
    User users[MAX_USERS];
    Item items[MAX_ITEMS];

    // Create users
    createUser(&users[0], "John Doe", 1);
    createUser(&users[1], "Jane Smith", 2);

    // Create items
    createItem(&items[0], "iPhone X", 1, 1000);
    createItem(&items[1], "MacBook Pro", 2, 2000);

    // Display initial items
    displayItems(items, 2);

    // Place bids
    bidOnItem(items, &users[0], 1500);
    bidOnItem(items, &users[1], 2500);

    // Display updated items
    displayItems(items, 2);

    return 0;
}