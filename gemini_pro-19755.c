//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 1000
#define MAX_BID_AMOUNT 1000000

typedef struct {
    char name[50];
    int price;
} Item;

typedef struct {
    char name[50];
    int amount;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];

int numItems = 0;
int numBids = 0;

void addItem(Item item) {
    strcpy(items[numItems].name, item.name);
    items[numItems].price = item.price;
    numItems++;
}

void addBid(Bid bid) {
    strcpy(bids[numBids].name, bid.name);
    bids[numBids].amount = bid.amount;
    numBids++;
}

void printItems() {
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - %d\n", i + 1, items[i].name, items[i].price);
    }
}

void printBids() {
    for (int i = 0; i < numBids; i++) {
        printf("%d. %s - %d\n", i + 1, bids[i].name, bids[i].amount);
    }
}

int main() {
    // Add some items to the auction
    Item item1 = {"Painting", 1000};
    Item item2 = {"Sculpture", 2000};
    Item item3 = {"Vase", 3000};
    addItem(item1);
    addItem(item2);
    addItem(item3);

    // Print the list of items
    printItems();

    // Get bids from users
    Bid bid1 = {"John", 1100};
    Bid bid2 = {"Mary", 1200};
    Bid bid3 = {"Bob", 1300};
    addBid(bid1);
    addBid(bid2);
    addBid(bid3);

    // Print the list of bids
    printBids();

    // Determine the winners
    int winningBidIndex = -1;
    int winningBidAmount = 0;
    for (int i = 0; i < numBids; i++) {
        if (bids[i].amount > winningBidAmount) {
            winningBidIndex = i;
            winningBidAmount = bids[i].amount;
        }
    }

    // Print the winning bid
    printf("The winning bid is:\n");
    printf("%s - %d\n", bids[winningBidIndex].name, bids[winningBidIndex].amount);

    return 0;
}