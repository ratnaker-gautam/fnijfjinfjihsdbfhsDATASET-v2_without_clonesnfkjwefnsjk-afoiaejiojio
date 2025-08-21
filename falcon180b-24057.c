//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char email[100];
    int bid;
    int highestBid;
} Bidder;

typedef struct {
    char name[50];
    int startingPrice;
    int currentPrice;
    Bidder highestBidder;
} Item;

void createBidder(Bidder *bidder) {
    printf("Enter your name: ");
    scanf("%s", bidder->name);
    printf("Enter your email: ");
    scanf("%s", bidder->email);
    bidder->bid = 0;
    bidder->highestBid = 0;
}

void createItem(Item *item) {
    printf("Enter the name of the item: ");
    scanf("%s", item->name);
    printf("Enter the starting price: ");
    scanf("%d", &item->startingPrice);
    item->currentPrice = item->startingPrice;
    item->highestBidder.bid = 0;
    item->highestBidder.highestBid = 0;
}

void displayItems(Item items[], int n) {
    printf("\nList of items:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s - Current price: $%d\n", i+1, items[i].name, items[i].currentPrice);
    }
}

void placeBid(Item *item, Bidder *bidder) {
    printf("\nEnter your bid: ");
    scanf("%d", &bidder->bid);
    if (bidder->bid > item->currentPrice) {
        item->currentPrice = bidder->bid;
        bidder->highestBid = bidder->bid;
        item->highestBidder = *bidder;
    } else if (bidder->bid == item->currentPrice) {
        if (strcmp(bidder->name, item->highestBidder.name)!= 0) {
            bidder->highestBid = bidder->bid;
            item->highestBidder = *bidder;
        }
    }
    printf("\nYour bid has been placed.\n");
}

void displayBids(Item item) {
    printf("\nBids for %s:\n", item.name);
    printf("Highest bid: $%d by %s\n", item.highestBidder.highestBid, item.highestBidder.name);
}

int main() {
    int n;
    printf("Enter the number of items: ");
    scanf("%d", &n);
    Item items[n];
    for (int i = 0; i < n; i++) {
        createItem(&items[i]);
    }
    int m;
    printf("\nEnter the number of bidders: ");
    scanf("%d", &m);
    Bidder bidders[m];
    for (int i = 0; i < m; i++) {
        createBidder(&bidders[i]);
    }
    int choice;
    while (1) {
        printf("\nChoose an option:\n1. Place a bid\n2. Display items\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("\nEnter the item number: ");
                scanf("%d", &choice);
                placeBid(&items[choice-1], &bidders[0]);
                break;
            case 2:
                displayItems(items, n);
                break;
            case 3:
                exit(0);
            default:
                printf("\nInvalid choice.\n");
        }
    }
    return 0;
}