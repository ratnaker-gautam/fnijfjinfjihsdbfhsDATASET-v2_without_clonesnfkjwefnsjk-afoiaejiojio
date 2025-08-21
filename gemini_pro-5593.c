//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    char name[50];
    int price;
    int numBids;
    char** bids;
};

struct Auction {
    char name[50];
    int numItems;
    struct Item* items;
};

void printItem(struct Item* item) {
    printf("Name: %s\n", item->name);
    printf("Price: %d\n", item->price);
    printf("Number of bids: %d\n", item->numBids);
    for (int i = 0; i < item->numBids; i++) {
        printf("Bid %d: %s\n", i+1, item->bids[i]);
    }
}

void printAuction(struct Auction* auction) {
    printf("Name: %s\n", auction->name);
    printf("Number of items: %d\n", auction->numItems);
    for (int i = 0; i < auction->numItems; i++) {
        printItem(&auction->items[i]);
    }
}

int main() {
    // Create an auction
    struct Auction auction;
    strcpy(auction.name, "My Amazing Auction");
    auction.numItems = 3;
    auction.items = (struct Item*)malloc(sizeof(struct Item) * auction.numItems);

    // Create the first item
    strcpy(auction.items[0].name, "Item 1");
    auction.items[0].price = 100;
    auction.items[0].numBids = 0;
    auction.items[0].bids = (char**)malloc(sizeof(char*) * auction.items[0].numBids);

    // Create the second item
    strcpy(auction.items[1].name, "Item 2");
    auction.items[1].price = 200;
    auction.items[1].numBids = 0;
    auction.items[1].bids = (char**)malloc(sizeof(char*) * auction.items[1].numBids);

    // Create the third item
    strcpy(auction.items[2].name, "Item 3");
    auction.items[2].price = 300;
    auction.items[2].numBids = 0;
    auction.items[2].bids = (char**)malloc(sizeof(char*) * auction.items[2].numBids);

    // Print the auction
    printAuction(&auction);

    // Free the memory allocated for the auction
    for (int i = 0; i < auction.numItems; i++) {
        for (int j = 0; j < auction.items[i].numBids; j++) {
            free(auction.items[i].bids[j]);
        }
        free(auction.items[i].bids);
    }
    free(auction.items);

    return 0;
}