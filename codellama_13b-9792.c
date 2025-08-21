//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100

struct item {
    char name[100];
    int price;
    int bids[MAX_BIDS];
    int num_bids;
};

struct auction {
    struct item items[MAX_ITEMS];
    int num_items;
};

void add_item(struct auction *auction, char *name, int price) {
    struct item *item = &auction->items[auction->num_items];
    strcpy(item->name, name);
    item->price = price;
    item->num_bids = 0;
}

void add_bid(struct auction *auction, int item_index, int bid) {
    struct item *item = &auction->items[item_index];
    item->bids[item->num_bids] = bid;
    item->num_bids++;
}

void print_auction(struct auction *auction) {
    for (int i = 0; i < auction->num_items; i++) {
        struct item *item = &auction->items[i];
        printf("%s (%d): ", item->name, item->price);
        for (int j = 0; j < item->num_bids; j++) {
            printf("%d ", item->bids[j]);
        }
        printf("\n");
    }
}

int main() {
    struct auction auction;
    auction.num_items = 0;

    add_item(&auction, "Item 1", 10);
    add_item(&auction, "Item 2", 20);
    add_item(&auction, "Item 3", 30);

    add_bid(&auction, 0, 15);
    add_bid(&auction, 1, 25);
    add_bid(&auction, 2, 35);

    print_auction(&auction);

    return 0;
}