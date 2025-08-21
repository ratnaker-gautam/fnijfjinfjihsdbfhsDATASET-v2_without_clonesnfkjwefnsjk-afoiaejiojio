//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char *name;
    double price;
} Item;

typedef struct {
    int id;
    char *name;
    double bid;
} Bid;

int compareItems(const void *a, const void *b) {
    Item *item1 = (Item *)a;
    Item *item2 = (Item *)b;
    return item1->price - item2->price;
}

int compareBids(const void *a, const void *b) {
    Bid *bid1 = (Bid *)a;
    Bid *bid2 = (Bid *)b;
    return bid2->bid - bid1->bid;
}

void printItem(Item *item) {
    printf("Item %d: %s (%f)\n", item->id, item->name, item->price);
}

void printBid(Bid *bid) {
    printf("Bid %d: %s (%f)\n", bid->id, bid->name, bid->bid);
}

int main() {
    // Create some items.
    Item items[] = {
        {1, "Item 1", 10.0},
        {2, "Item 2", 20.0},
        {3, "Item 3", 30.0},
    };

    // Create some bids.
    Bid bids[] = {
        {1, "Bid 1", 15.0},
        {2, "Bid 2", 25.0},
        {3, "Bid 3", 35.0},
    };

    // Sort the items by price.
    qsort(items, sizeof(items) / sizeof(Item), sizeof(Item), compareItems);

    // Sort the bids by bid amount.
    qsort(bids, sizeof(bids) / sizeof(Bid), sizeof(Bid), compareBids);

    // Print the items.
    printf("Items:\n");
    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        printItem(&items[i]);
    }

    // Print the bids.
    printf("\nBids:\n");
    for (int i = 0; i < sizeof(bids) / sizeof(Bid); i++) {
        printBid(&bids[i]);
    }

    // Match the bids to the items.
    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        for (int j = 0; j < sizeof(bids) / sizeof(Bid); j++) {
            if (items[i].id == bids[j].id) {
                items[i].price = bids[j].bid;
            }
        }
    }

    // Print the updated items.
    printf("\nUpdated Items:\n");
    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        printItem(&items[i]);
    }

    return 0;
}