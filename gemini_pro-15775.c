//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_BIDS 100

typedef struct {
    char *name;
    int price;
} Item;

typedef struct {
    char *bidder;
    int amount;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int num_items = 0;
int num_bids = 0;

void add_item(char *name, int price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }

    items[num_items].name = strdup(name);
    items[num_items].price = price;
    num_items++;
}

void add_bid(char *bidder, int amount) {
    if (num_bids >= MAX_BIDS) {
        printf("Error: Too many bids.\n");
        return;
    }

    bids[num_bids].bidder = strdup(bidder);
    bids[num_bids].amount = amount;
    num_bids++;
}

void print_items() {
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%d\n", items[i].name, items[i].price);
    }
}

void print_bids() {
    for (int i = 0; i < num_bids; i++) {
        printf("%s: $%d\n", bids[i].bidder, bids[i].amount);
    }
}

int main() {
    srand(time(NULL));

    // Add some items to the auction.
    add_item("Cyberpunk 2077", 60);
    add_item("The Witcher 3: Wild Hunt", 40);
    add_item("Red Dead Redemption 2", 60);
    add_item("Grand Theft Auto V", 30);
    add_item("Assassin's Creed Valhalla", 60);

    // Print the items.
    printf("Items:\n");
    print_items();

    // Simulate some bidding.
    for (int i = 0; i < 10; i++) {
        // Get a random bidder.
        char *bidder = "Bidder ";
        char num[2];
        sprintf(num, "%d", rand() % 100 + 1);
        strcat(bidder, num);

        // Get a random amount.
        int amount = rand() % 100 + 1;

        // Get a random item.
        int item = rand() % num_items;

        // Add the bid.
        add_bid(bidder, amount);
    }

    // Print the bids.
    printf("\nBids:\n");
    print_bids();

    // Find the winner for each item.
    for (int i = 0; i < num_items; i++) {
        int winning_bid = -1;
        char *winning_bidder = NULL;

        for (int j = 0; j < num_bids; j++) {
            if (bids[j].amount > winning_bid && strcmp(items[i].name, bids[j].bidder) == 0) {
                winning_bid = bids[j].amount;
                winning_bidder = bids[j].bidder;
            }
        }

        // Print the winner.
        printf("\nThe winner of %s is %s with a bid of $%d.\n", items[i].name, winning_bidder, winning_bid);
    }

    return 0;
}