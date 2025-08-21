//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_USERS 50
#define MAX_BIDS 100

typedef struct {
    char name[30];
    int balance;
} User;

typedef struct {
    int itemID;
    char itemName[50];
    int startingPrice;
    int highestBid;
    User highestBidder;
} Item;

void initialize(User users[], int numUsers) {
    for (int i = 0; i < numUsers; i++) {
        strcpy(users[i].name, "User");
        users[i].balance = 1000;
    }
}

void initializeItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        items[i].itemID = i;
        items[i].highestBid = 0;
        items[i].highestBidder.balance = 0;
    }
}

void displayItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("Item %d: %s - Starting price: $%d - Highest bid: $%d - Highest bidder: %s\n", items[i].itemID, items[i].itemName, items[i].startingPrice, items[i].highestBid, items[i].highestBidder.name);
    }
}

void placeBid(Item items[], User users[], int numItems, int numUsers, int itemID, int bidAmount) {
    for (int i = 0; i < numItems; i++) {
        if (items[i].itemID == itemID) {
            if (bidAmount > items[i].highestBid) {
                items[i].highestBid = bidAmount;
                items[i].highestBidder = users[users[i].balance == bidAmount? 0 : 1];
            }
        }
    }
}

void main() {
    User users[MAX_USERS];
    initialize(users, 2);

    Item items[MAX_ITEMS];
    initializeItems(items, 3);

    displayItems(items, 3);

    placeBid(items, users, 3, 2, 0, 200);
    placeBid(items, users, 3, 2, 1, 300);
    placeBid(items, users, 3, 2, 2, 400);

    displayItems(items, 3);
}