//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_USERS 100

typedef struct {
    char name[50];
    int id;
} User;

typedef struct {
    char name[100];
    int minBid;
    int currentBid;
    User highestBidder;
} Item;

User users[MAX_USERS];
Item items[MAX_ITEMS];

int numUsers = 0;
int numItems = 0;

void registerUser(char* name) {
    User* newUser = &users[numUsers];
    strcpy(newUser->name, name);
    newUser->id = numUsers;
    numUsers++;
}

int getUserID(char* name) {
    for (int i = 0; i < numUsers; i++) {
        if (strcmp(users[i].name, name) == 0) {
            return users[i].id;
        }
    }
    return -1;
}

void addItem(char* name, int minBid) {
    Item* newItem = &items[numItems];
    strcpy(newItem->name, name);
    newItem->minBid = minBid;
    newItem->currentBid = minBid;
    newItem->highestBidder.id = -1;
    numItems++;
}

int getItemID(char* name) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void placeBid(int userID, int itemID, int bid) {
    if (bid < items[itemID].minBid) {
        printf("Bid too low.\n");
        return;
    }
    if (items[itemID].currentBid == bid) {
        printf("Bid already placed.\n");
        return;
    }
    if (items[itemID].highestBidder.id == userID) {
        printf("Cannot bid against yourself.\n");
        return;
    }
    items[itemID].currentBid = bid;
    items[itemID].highestBidder = users[userID];
    printf("Bid placed.\n");
}

void displayItems() {
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - Current bid: $%d - Highest bidder: %s\n", i+1, items[i].name, items[i].currentBid, items[i].highestBidder.name);
    }
}

void displayUsers() {
    printf("Users:\n");
    for (int i = 0; i < numUsers; i++) {
        printf("%d. %s\n", i+1, users[i].name);
    }
}

int main() {
    registerUser("Alice");
    registerUser("Bob");
    addItem("Laptop", 500);
    addItem("Phone", 200);
    displayItems();
    placeBid(0, 0, 600);
    displayItems();
    placeBid(1, 1, 250);
    displayItems();
    placeBid(0, 1, 550);
    displayItems();
    return 0;
}