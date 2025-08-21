//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEM_NUMBER 10

typedef struct Item {
    char name[20];
    int starting_price;
    int current_price;
    int num_bids;
    struct Bid *bids;
} Item;

typedef struct Bid {
    int bidder_id;
    int bid_amount;
    struct Bid *next;
} Bid;

Item items[MAX_ITEM_NUMBER];

void initialize_items() {
    for (int i = 0; i < MAX_ITEM_NUMBER; i++) {
        items[i].name[0] = '\0';
        items[i].starting_price = 0;
        items[i].current_price = 0;
        items[i].num_bids = 0;
        items[i].bids = NULL;
    }
}

void add_item(char *name, int starting_price) {
    for (int i = 0; i < MAX_ITEM_NUMBER; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].starting_price = starting_price;
            items[i].current_price = starting_price;
            items[i].num_bids = 0;
            items[i].bids = NULL;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void place_bid(int bidder_id, int bid_amount) {
    for (int i = 0; i < MAX_ITEM_NUMBER; i++) {
        if (strcmp(items[i].name, "Item 1") == 0) {
            Bid *new_bid = malloc(sizeof(Bid));
            new_bid->bidder_id = bidder_id;
            new_bid->bid_amount = bid_amount;
            new_bid->next = items[i].bids;
            items[i].bids = new_bid;
            items[i].current_price = bid_amount;
            items[i].num_bids++;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void show_auction_results() {
    for (int i = 0; i < MAX_ITEM_NUMBER; i++) {
        if (items[i].name[0] != '\0') {
            printf("Item: %s\n", items[i].name);
            printf("Starting Price: %d\n", items[i].starting_price);
            printf("Current Price: %d\n", items[i].current_price);
            printf("Number of Bids: %d\n", items[i].num_bids);
            printf("Bids:\n");
            for (Bid *bid = items[i].bids; bid; bid = bid->next) {
                printf("Bidder ID: %d, Bid Amount: %d\n", bid->bidder_id, bid->bid_amount);
            }
            printf("\n");
        }
    }
}

int main() {
    initialize_items();

    add_item("Item 1", 100);
    add_item("Item 2", 200);
    add_item("Item 3", 300);

    place_bid(1, 120);
    place_bid(2, 150);
    place_bid(3, 180);

    show_auction_results();

    return 0;
}