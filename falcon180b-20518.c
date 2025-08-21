//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 10
#define MAX_BIDS 100

typedef struct {
    char name[50];
    int bid;
} Bidder;

typedef struct {
    char name[50];
    int starting_price;
    int current_price;
    Bidder highest_bidder;
} Item;

void generate_random_name(char* name) {
    for (int i = 0; i < 5; i++) {
        name[i] = 'A' + rand() % 26;
    }
    name[5] = '\0';
}

void print_item(Item* item) {
    printf("Item Name: %s\n", item->name);
    printf("Starting Price: $%d\n", item->starting_price);
    printf("Current Price: $%d\n", item->current_price);
    printf("Highest Bidder: %s with a bid of $%d\n", item->highest_bidder.name, item->highest_bidder.bid);
}

void place_bid(Item* item, Bidder* bidder, int bid) {
    if (bid > item->current_price) {
        item->current_price = bid;
        item->highest_bidder = *bidder;
    }
}

int main() {
    srand(time(NULL));

    Item items[MAX_ITEMS];
    Bidder bidders[MAX_BIDDERS];

    // Populate items and bidders
    for (int i = 0; i < MAX_ITEMS; i++) {
        generate_random_name(items[i].name);
        items[i].starting_price = rand() % 100;
        items[i].current_price = items[i].starting_price;
        items[i].highest_bidder.bid = 0;
    }

    for (int i = 0; i < MAX_BIDDERS; i++) {
        generate_random_name(bidders[i].name);
    }

    // Simulate auction
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            for (int k = 0; k < MAX_BIDDERS; k++) {
                if (bidders[k].bid > items[j].current_price) {
                    place_bid(&items[j], &bidders[k], bidders[k].bid);
                }
            }
        }
        for (int j = 0; j < MAX_ITEMS; j++) {
            print_item(&items[j]);
        }
    }

    return 0;
}