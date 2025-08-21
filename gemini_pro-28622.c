//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int id;
    char *name;
    float price;
} Item;

typedef struct {
    int id;
    char *name;
    float bid;
} Bid;

int compare_items(const void *a, const void *b) {
    Item *ia = (Item *)a;
    Item *ib = (Item *)b;
    return ia->id - ib->id;
}

int compare_bids(const void *a, const void *b) {
    Bid *ia = (Bid *)a;
    Bid *ib = (Bid *)b;
    return ia->bid - ib->bid;
}

int main() {
    srand(time(NULL));

    // Create a list of items
    Item items[] = {
        {1, "Apple", 10.0},
        {2, "Banana", 5.0},
        {3, "Orange", 7.0},
        {4, "Grape", 3.0},
        {5, "Strawberry", 6.0},
    };

    // Sort the items by ID
    qsort(items, 5, sizeof(Item), compare_items);

    // Create a list of bids
    Bid bids[] = {
        {1, "Alice", 12.0},
        {2, "Bob", 6.0},
        {3, "Charlie", 8.0},
        {4, "Dave", 4.0},
        {5, "Eve", 7.0},
    };

    // Sort the bids by bid amount
    qsort(bids, 5, sizeof(Bid), compare_bids);

    // Create an array to store the winning bids
    Bid winning_bids[5];

    // Iterate over the items
    for (int i = 0; i < 5; i++) {
        // Find the highest bid for the item
        Bid *highest_bid = NULL;
        for (int j = 0; j < 5; j++) {
            if (bids[j].id == items[i].id && (highest_bid == NULL || bids[j].bid > highest_bid->bid)) {
                highest_bid = &bids[j];
            }
        }

        // If there is a winning bid, store it in the array
        if (highest_bid != NULL) {
            winning_bids[i] = *highest_bid;
        }
    }

    // Print the winning bids
    printf("Winning bids:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s won item %d for $%.2f\n", winning_bids[i].name, winning_bids[i].id, winning_bids[i].bid);
    }

    return 0;
}