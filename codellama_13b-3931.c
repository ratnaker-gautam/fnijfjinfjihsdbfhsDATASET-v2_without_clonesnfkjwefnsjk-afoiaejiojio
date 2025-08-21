//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: imaginative
// Imaginary C Digital Auction System Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structures
typedef struct {
    char name[50];
    int bid;
} Bidder;

typedef struct {
    char name[50];
    int price;
} Item;

// Functions
void displayBidders(Bidder bidders[], int numBidders) {
    printf("List of bidders: \n");
    for (int i = 0; i < numBidders; i++) {
        printf("%s: %d\n", bidders[i].name, bidders[i].bid);
    }
}

void displayItems(Item items[], int numItems) {
    printf("List of items: \n");
    for (int i = 0; i < numItems; i++) {
        printf("%s: %d\n", items[i].name, items[i].price);
    }
}

void auction(Bidder bidders[], Item items[], int numBidders, int numItems) {
    int i, j;
    int bidderIndex;
    int itemIndex;
    int highestBid;
    char winner[50];

    // Initialize highest bid and winner
    highestBid = 0;
    strcpy(winner, "");

    // Loop through each bidder and item
    for (i = 0; i < numBidders; i++) {
        for (j = 0; j < numItems; j++) {
            // Check if bidder has bidded on item
            if (bidders[i].bid > 0 && items[j].price > 0) {
                // Check if bidder's bid is higher than highest bid
                if (bidders[i].bid > highestBid) {
                    // Set highest bid and winner
                    highestBid = bidders[i].bid;
                    strcpy(winner, bidders[i].name);

                    // Decrement item price
                    items[j].price -= highestBid;

                    // Print winner and item name
                    printf("Winner: %s, Item: %s\n", winner, items[j].name);
                }
            }
        }
    }
}

// Main function
int main() {
    // Initialize bidders and items
    Bidder bidders[5];
    Item items[5];

    // Set bidders and items
    strcpy(bidders[0].name, "Alice");
    bidders[0].bid = 100;
    strcpy(bidders[1].name, "Bob");
    bidders[1].bid = 150;
    strcpy(bidders[2].name, "Charlie");
    bidders[2].bid = 200;
    strcpy(bidders[3].name, "David");
    bidders[3].bid = 120;
    strcpy(bidders[4].name, "Eve");
    bidders[4].bid = 180;

    strcpy(items[0].name, "Item 1");
    items[0].price = 500;
    strcpy(items[1].name, "Item 2");
    items[1].price = 300;
    strcpy(items[2].name, "Item 3");
    items[2].price = 200;
    strcpy(items[3].name, "Item 4");
    items[3].price = 150;
    strcpy(items[4].name, "Item 5");
    items[4].price = 100;

    // Display bidders and items
    displayBidders(bidders, 5);
    displayItems(items, 5);

    // Call auction function
    auction(bidders, items, 5, 5);

    // Print final prices
    printf("Final prices:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s: %d\n", items[i].name, items[i].price);
    }

    return 0;
}