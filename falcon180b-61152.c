//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MAX_BIDS 1000
#define MAX_ITEM_NAME 100
#define MAX_BIDDER_NAME 100

typedef struct {
    char name[MAX_ITEM_NAME];
    int value;
    int highest_bid;
    int highest_bidder;
} Item;

typedef struct {
    char name[MAX_BIDDER_NAME];
    int bid;
} Bidder;

int main() {
    int num_items, num_bidders;
    scanf("%d %d", &num_items, &num_bidders);

    Item items[num_items];
    Bidder bidders[num_bidders];

    for (int i = 0; i < num_items; i++) {
        scanf("%s %d", items[i].name, &items[i].value);
        items[i].highest_bid = 0;
        items[i].highest_bidder = -1;
    }

    for (int i = 0; i < num_bidders; i++) {
        scanf("%s", bidders[i].name);
        bidders[i].bid = 0;
    }

    int current_item = 0;
    while (current_item < num_items) {
        printf("Current item: %s\n", items[current_item].name);
        printf("Current highest bid: $%d by bidder %d\n", items[current_item].highest_bid, items[current_item].highest_bidder + 1);

        int max_bid = 0;
        int max_bidder = -1;

        for (int i = 0; i < num_bidders; i++) {
            if (bidders[i].bid > max_bid) {
                max_bid = bidders[i].bid;
                max_bidder = i;
            }
        }

        if (max_bid > items[current_item].highest_bid) {
            items[current_item].highest_bid = max_bid;
            items[current_item].highest_bidder = max_bidder;
        }

        printf("Enter your bid (0 to exit): ");
        scanf("%d", &bidders[max_bidder].bid);

        if (bidders[max_bidder].bid == 0) {
            current_item++;
        }
    }

    printf("Auction ended.\n");

    return 0;
}