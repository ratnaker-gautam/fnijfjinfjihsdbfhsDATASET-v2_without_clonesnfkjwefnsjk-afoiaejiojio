//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int start_price;
    int current_price;
    int num_bids;
    struct Bidder *bidders;
} Item;

typedef struct Bidder {
    char name[20];
    int bid_amount;
    struct Bidder *next;
} Bidder;

Item items[MAX_ITEMS];

void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].start_price = 0;
        items[i].current_price = 0;
        items[i].num_bids = 0;
        items[i].bidders = NULL;
    }
}

void add_item(char *name, int start_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].start_price = start_price;
            items[i].current_price = start_price;
            items[i].num_bids = 0;
            items[i].bidders = NULL;
            return;
        }
    }

    printf("Error: No more items can be added.\n");
}

void place_bid(char *name, int bid_amount) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            Bidder *new_bidder = malloc(sizeof(Bidder));
            new_bidder->name[0] = '\0';
            strcpy(new_bidder->name, name);
            new_bidder->bid_amount = bid_amount;
            new_bidder->next = items[i].bidders;
            items[i].bidders = new_bidder;
            items[i].current_price = bid_amount;
            items[i].num_bids++;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void show_auction_results() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item: %s\n", items[i].name);
        printf("Start Price: %d\n", items[i].start_price);
        printf("Current Price: %d\n", items[i].current_price);
        printf("Number of Bids: %d\n", items[i].num_bids);
        printf("Bidders:\n");
        for (Bidder *bidder = items[i].bidders; bidder; bidder = bidder->next) {
            printf("  %s: %d\n", bidder->name, bidder->bid_amount);
        }
        printf("\n");
    }
}

int main() {
    initialize_items();

    add_item("A", 100);
    add_item("B", 200);
    add_item("C", 300);

    place_bid("John Doe", 150);
    place_bid("Jane Doe", 220);
    place_bid("Bill Smith", 170);

    show_auction_results();

    return 0;
}