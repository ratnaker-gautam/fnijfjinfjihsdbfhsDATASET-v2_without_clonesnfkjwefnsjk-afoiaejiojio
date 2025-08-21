//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 100

typedef struct bidder {
    char name[50];
    int bids[MAX_ITEMS];
} bidder_t;

typedef struct item {
    char name[50];
    int price;
    int current_bid;
} item_t;

int main() {
    // Create bidders and items
    bidder_t bidders[MAX_BIDDERS] = {
        {"Alice", {0}},
        {"Bob", {0}},
        {"Charlie", {0}},
        {"David", {0}},
        {"Eve", {0}},
        {"Frank", {0}},
        {"George", {0}},
        {"Harry", {0}},
        {"Ivy", {0}},
        {"Jack", {0}}
    };

    item_t items[MAX_ITEMS] = {
        {"Auction Item 1", 100, 0},
        {"Auction Item 2", 200, 0},
        {"Auction Item 3", 300, 0},
        {"Auction Item 4", 400, 0},
        {"Auction Item 5", 500, 0},
        {"Auction Item 6", 600, 0},
        {"Auction Item 7", 700, 0},
        {"Auction Item 8", 800, 0},
        {"Auction Item 9", 900, 0},
        {"Auction Item 10", 1000, 0}
    };

    // Display the items for auction
    printf("Items for auction:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s - $%d\n", items[i].name, items[i].price);
    }

    // Start the auction
    printf("Auction starting...\n");
    int current_bidder = 0;
    int current_item = 0;
    int highest_bid = 0;
    int highest_bidder = 0;

    while (current_bidder < MAX_BIDDERS) {
        printf("Bidder %s, what is your bid on item %s? $", bidders[current_bidder].name, items[current_item].name);
        scanf("%d", &bidders[current_bidder].bids[current_item]);

        if (bidders[current_bidder].bids[current_item] > highest_bid) {
            highest_bid = bidders[current_bidder].bids[current_item];
            highest_bidder = current_bidder;
        }

        printf("Current highest bid: $%d by bidder %s\n", highest_bid, bidders[highest_bidder].name);

        if (highest_bid > items[current_item].price) {
            items[current_item].current_bid = highest_bid;
            items[current_item].price = highest_bid;
            current_item++;
        } else {
            current_item = 0;
            current_bidder++;
        }
    }

    // Display the winners
    printf("Auction complete!\n");
    printf("Winners:\n");
    for (int i = 0; i < MAX_BIDDERS; i++) {
        printf("%s won auction item %s with a bid of $%d\n", bidders[i].name, items[bidders[i].bids[0]].name, items[bidders[i].bids[0]].price);
    }

    return 0;
}