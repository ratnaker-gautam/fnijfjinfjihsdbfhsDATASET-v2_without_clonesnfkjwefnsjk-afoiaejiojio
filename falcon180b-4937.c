//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define MAX_BIDS 100

typedef struct {
    char name[50];
    int id;
} Bidder;

typedef struct {
    char name[100];
    int id;
    int price;
    Bidder* owner;
} Item;

void createBidder(Bidder* bidder, char* name, int id) {
    strcpy(bidder->name, name);
    bidder->id = id;
}

void createItem(Item* item, char* name, int id, int price) {
    strcpy(item->name, name);
    item->id = id;
    item->price = price;
    item->owner = NULL;
}

void placeBid(Item* item, Bidder* bidder, int amount) {
    if (item->owner == NULL || bidder->id > item->owner->id) {
        item->owner = bidder;
        item->price = amount;
    }
}

void printBidders(Bidder* bidders, int numBidders) {
    for (int i = 0; i < numBidders; i++) {
        printf("%d. %s\n", bidders[i].id, bidders[i].name);
    }
}

void printItems(Item* items, int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - Owner: %d - Price: $%d\n", items[i].id, items[i].name, items[i].owner->id, items[i].price);
    }
}

int main() {
    // Create bidders
    Bidder bidders[MAX_BIDDERS];
    int numBidders = 0;

    createBidder(&bidders[numBidders], "Alice", 1);
    numBidders++;

    createBidder(&bidders[numBidders], "Bob", 2);
    numBidders++;

    // Create items
    Item items[MAX_ITEMS];
    int numItems = 0;

    createItem(&items[numItems], "Laptop", 1, 1000);
    numItems++;

    createItem(&items[numItems], "Phone", 2, 500);
    numItems++;

    // Place bids
    placeBid(&items[0], &bidders[0], 1100);
    placeBid(&items[1], &bidders[1], 600);

    // Print current state of auction
    printf("Current state of auction:\n");
    printBidders(bidders, numBidders);
    printItems(items, numItems);

    return 0;
}