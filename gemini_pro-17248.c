//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    char name[50];
    int price;
} Item;

typedef struct {
    char name[50];
    int bid;
    int item_id;
} Bid;

int main() {
    srand(time(NULL));

    // Initialize items
    Item items[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].price = rand() % 1000 + 1;
    }

    // Initialize bids
    Bid bids[MAX_BIDS];
    for (int i = 0; i < MAX_BIDS; i++) {
        sprintf(bids[i].name, "Bid %d", i + 1);
        bids[i].bid = rand() % 1000 + 1;
        bids[i].item_id = rand() % MAX_ITEMS;
    }

    // Print items
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s - %d\n", items[i].name, items[i].price);
    }

    // Print bids
    printf("\nBids:\n");
    for (int i = 0; i < MAX_BIDS; i++) {
        printf("%s - %d - %d\n", bids[i].name, bids[i].bid, bids[i].item_id);
    }

    // Match bids to items
    for (int i = 0; i < MAX_BIDS; i++) {
        Item *item = &items[bids[i].item_id];
        if (bids[i].bid > item->price) {
            item->price = bids[i].bid;
        }
    }

    // Print updated items
    printf("\nUpdated Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s - %d\n", items[i].name, items[i].price);
    }

    return 0;
}