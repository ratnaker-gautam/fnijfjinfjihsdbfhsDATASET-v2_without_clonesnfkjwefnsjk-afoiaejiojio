//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MIN_BID_INCREMENT 1
#define MAX_BID_INCREMENT 10

typedef struct {
    char name[50];
    int max_bid;
} Bidder;

typedef struct {
    char name[50];
    int starting_price;
    int current_price;
    char description[100];
} Item;

void generate_random_item(Item* item) {
    srand(time(0));
    item->starting_price = rand() % 100;
    item->current_price = item->starting_price;
    strcpy(item->name, "Random Item ");
    strcpy(item->description, "This is a random item with a random description.");
}

void generate_random_bidder(Bidder* bidder) {
    srand(time(0));
    bidder->max_bid = rand() % 100;
    strcpy(bidder->name, "Random Bidder ");
}

void print_item(Item* item) {
    printf("Name: %s\n", item->name);
    printf("Starting Price: $%d\n", item->starting_price);
    printf("Current Price: $%d\n", item->current_price);
    printf("Description: %s\n", item->description);
}

void print_bidder(Bidder* bidder) {
    printf("Name: %s\n", bidder->name);
    printf("Maximum Bid: $%d\n", bidder->max_bid);
}

int main() {
    Item items[MAX_ITEMS];
    Bidder bidders[MAX_BIDDERS];
    int num_items = 0;
    int num_bidders = 0;
    int i, j;

    // Generate random items
    for (i = 0; i < MAX_ITEMS; i++) {
        generate_random_item(&items[i]);
        num_items++;
    }

    // Generate random bidders
    for (i = 0; i < MAX_BIDDERS; i++) {
        generate_random_bidder(&bidders[i]);
        num_bidders++;
    }

    // Auction items
    for (i = 0; i < num_items; i++) {
        printf("Auctioning %s\n", items[i].name);
        int highest_bid = items[i].starting_price;
        int highest_bidder = -1;
        for (j = 0; j < num_bidders; j++) {
            if (bidders[j].max_bid >= highest_bid) {
                highest_bid = bidders[j].max_bid;
                highest_bidder = j;
            }
        }
        if (highest_bid > items[i].starting_price) {
            items[i].current_price = highest_bid;
            printf("Highest bid by %s: $%d\n", bidders[highest_bidder].name, items[i].current_price);
        } else {
            printf("No bids for %s\n", items[i].name);
        }
    }

    return 0;
}