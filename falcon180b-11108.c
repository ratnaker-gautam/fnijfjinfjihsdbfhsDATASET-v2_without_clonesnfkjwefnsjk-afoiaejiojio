//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 10
#define MAX_NAME_LENGTH 50
#define MAX_BID_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int bid;
} Bidder;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int start_price;
    int current_price;
    Bidder highest_bidder;
} Item;

void generate_random_name(char* name) {
    char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int length = rand() % MAX_NAME_LENGTH + 1;
    for (int i = 0; i < length; i++) {
        name[i] = letters[rand() % strlen(letters)];
    }
    name[length] = '\0';
}

void generate_random_bid(int* bid) {
    *bid = rand() % MAX_BID_LENGTH + 1;
}

void print_item(Item* item) {
    printf("Item name: %s\n", item->name);
    printf("Starting price: $%d\n", item->start_price);
    printf("Current price: $%d\n", item->current_price);
    printf("Highest bidder: %s with a bid of $%d\n\n", item->highest_bidder.name, item->highest_bidder.bid);
}

void place_bid(Item* item, Bidder* bidder) {
    if (item->current_price <= bidder->bid) {
        item->current_price = bidder->bid;
        item->highest_bidder = *bidder;
    }
}

int main() {
    srand(time(NULL));

    Item items[MAX_ITEMS];
    Bidder bidders[MAX_BIDDERS];

    int num_items = rand() % MAX_ITEMS + 1;
    for (int i = 0; i < num_items; i++) {
        generate_random_name(items[i].name);
        items[i].start_price = rand() % 1000 + 1;
        items[i].current_price = items[i].start_price;
    }

    int num_bidders = rand() % MAX_BIDDERS + 1;
    for (int i = 0; i < num_bidders; i++) {
        generate_random_name(bidders[i].name);
        generate_random_bid(&bidders[i].bid);
    }

    int highest_bid = 0;
    for (int i = 0; i < num_items; i++) {
        for (int j = 0; j < num_bidders; j++) {
            place_bid(&items[i], &bidders[j]);
        }
        if (items[i].current_price > highest_bid) {
            highest_bid = items[i].current_price;
        }
    }

    printf("Digital Auction System\n\n");
    for (int i = 0; i < num_items; i++) {
        print_item(&items[i]);
    }

    printf("\nHighest bid: $%d\n", highest_bid);

    return 0;
}