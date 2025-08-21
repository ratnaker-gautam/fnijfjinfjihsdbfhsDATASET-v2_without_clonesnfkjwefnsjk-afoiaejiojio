//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    char name[100];
    int price;
} Item;

typedef struct {
    char name[100];
    int bid;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int num_items = 0;
int num_bids = 0;

void add_item(char *name, int price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: too many items\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    num_items++;
}

void add_bid(char *name, int bid) {
    if (num_bids >= MAX_BIDS) {
        printf("Error: too many bids\n");
        return;
    }
    strcpy(bids[num_bids].name, name);
    bids[num_bids].bid = bid;
    num_bids++;
}

void print_items() {
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d\n", items[i].name, items[i].price);
    }
}

void print_bids() {
    for (int i = 0; i < num_bids; i++) {
        printf("%s: %d\n", bids[i].name, bids[i].bid);
    }
}

int main() {
    // Add some items to the auction
    add_item("Mona Lisa", 1000000);
    add_item("Starry Night", 500000);
    add_item("The Scream", 300000);

    // Add some bids to the auction
    add_bid("Alice", 1100000);
    add_bid("Bob", 550000);
    add_bid("Charlie", 350000);

    // Print the items and bids
    printf("Items:\n");
    print_items();
    printf("\nBids:\n");
    print_bids();

    // Find the highest bid for each item
    for (int i = 0; i < num_items; i++) {
        int highest_bid = -1;
        char highest_bidder[100];
        for (int j = 0; j < num_bids; j++) {
            if (strcmp(bids[j].name, items[i].name) == 0 && bids[j].bid > highest_bid) {
                highest_bid = bids[j].bid;
                strcpy(highest_bidder, bids[j].name);
            }
        }
        if (highest_bid != -1) {
            printf("%s was sold to %s for %d\n", items[i].name, highest_bidder, highest_bid);
        } else {
            printf("%s did not sell\n", items[i].name);
        }
    }

    return 0;
}