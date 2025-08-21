//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 50
#define MAX_BID_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int price;
    int highest_bid;
    char bidder[MAX_NAME_LENGTH];
} Item;

void display_items(Item items[MAX_ITEMS]) {
    int i;
    printf("\nItems for Auction:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        printf("\nItem %d: %s - Current Price: %d", i+1, items[i].name, items[i].price);
    }
}

void get_bid(Item *item, char name[MAX_NAME_LENGTH]) {
    int bid;
    printf("\nEnter your bid for %s: ", item->name);
    scanf("%d", &bid);

    if (bid <= item->price) {
        printf("Error: Your bid must be higher than the current price.\n");
        return;
    }

    item->price = bid;
    strcpy(item->bidder, name);
}

int main() {
    Item items[MAX_ITEMS];
    int i;
    char name[MAX_NAME_LENGTH];

    // Initialize items
    strcpy(items[0].name, "Laptop");
    items[0].price = 500;
    items[0].highest_bid = 0;

    strcpy(items[1].name, "Smartphone");
    items[1].price = 300;
    items[1].highest_bid = 0;

    strcpy(items[2].name, "Tablet");
    items[2].price = 200;
    items[2].highest_bid = 0;

    strcpy(items[3].name, "Watch");
    items[3].price = 100;
    items[3].highest_bid = 0;

    strcpy(items[4].name, "Headphones");
    items[4].price = 80;
    items[4].highest_bid = 0;

    // Display items and allow bids
    while (1) {
        display_items(items);
        printf("\nEnter your name: ");
        scanf("%s", name);

        for (i = 0; i < MAX_ITEMS; i++) {
            if (items[i].highest_bid > 0) {
                printf("\n%s won Item %d for %d.\n", items[i].bidder, i+1, items[i].price);
                continue;
            }

            get_bid(&items[i], name);
        }

        // Check if there are no more bids
        int no_more_bids = 1;
        for (i = 0; i < MAX_ITEMS; i++) {
            if (items[i].highest_bid <= 0) {
                no_more_bids = 0;
                break;
            }
        }

        if (no_more_bids) {
            printf("\nAll items have been sold.\n");
            break;
        }
    }

    return 0;
}