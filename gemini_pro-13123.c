//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 1000

typedef struct {
    char name[51];
    double bid;
} Bid;

typedef struct {
    char name[51];
    double starting_price;
    int num_bids;
    Bid bids[MAX_BIDS];
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, double starting_price) {
    strcpy(items[num_items].name, name);
    items[num_items].starting_price = starting_price;
    items[num_items].num_bids = 0;
    num_items++;
}

void add_bid(char *item_name, char *bidder_name, double bid) {
    int i, j;

    // Find the item
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, item_name) == 0) {
            break;
        }
    }

    // Check if the item was found
    if (i == num_items) {
        printf("Item not found.\n");
        return;
    }

    // Find the bidder
    for (j = 0; j < items[i].num_bids; j++) {
        if (strcmp(items[i].bids[j].name, bidder_name) == 0) {
            break;
        }
    }

    // Check if the bidder was found
    if (j == items[i].num_bids) {
        strcpy(items[i].bids[items[i].num_bids].name, bidder_name);
        items[i].bids[items[i].num_bids].bid = bid;
        items[i].num_bids++;
    } else {
        items[i].bids[j].bid = bid;
    }
}

void print_items() {
    int i, j;

    for (i = 0; i < num_items; i++) {
        printf("%s (starting price: $%.2f)\n", items[i].name, items[i].starting_price);

        for (j = 0; j < items[i].num_bids; j++) {
            printf("  %s: $%.2f\n", items[i].bids[j].name, items[i].bids[j].bid);
        }
    }
}

int main() {
    // Add some items
    add_item("Mona Lisa", 1000000.00);
    add_item("Starry Night", 500000.00);
    add_item("The Scream", 1200000.00);

    // Add some bids
    add_bid("Mona Lisa", "Alice", 1100000.00);
    add_bid("Mona Lisa", "Bob", 1200000.00);
    add_bid("Starry Night", "Alice", 550000.00);
    add_bid("Starry Night", "Bob", 600000.00);
    add_bid("The Scream", "Alice", 1300000.00);
    add_bid("The Scream", "Bob", 1400000.00);

    // Print the items
    print_items();

    return 0;
}