//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 10

typedef struct {
    char name[50];
    int id;
    int max_bid;
} bidder;

typedef struct {
    char name[100];
    int id;
    int current_bid;
    int highest_bidder_id;
} item;

void initialize_bidders(bidder* bidders) {
    int i;
    for (i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].id = i + 1;
        bidders[i].max_bid = 0;
    }
}

void initialize_items(item* items) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i + 1;
        items[i].current_bid = 0;
        items[i].highest_bidder_id = 0;
    }
}

void display_items(item* items) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - Current bid: $%d - Highest bidder: %d\n", items[i].id, items[i].name, items[i].current_bid, items[i].highest_bidder_id);
    }
}

int place_bid(bidder* bidders, item* items, int item_id, int bid_amount) {
    int i;
    for (i = 0; i < MAX_BIDDERS; i++) {
        if (bidders[i].id == bid_amount) {
            if (items[item_id - 1].current_bid < bid_amount) {
                items[item_id - 1].current_bid = bid_amount;
                items[item_id - 1].highest_bidder_id = bidders[i].id;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    bidder bidders[MAX_BIDDERS];
    item items[MAX_ITEMS];

    initialize_bidders(bidders);
    initialize_items(items);

    int choice;
    while (1) {
        printf("\nDigital Auction System\n");
        printf("1. Place a bid\n2. Display items\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter item ID: ");
            int item_id;
            scanf("%d", &item_id);

            printf("Enter your bid amount: $");
            int bid_amount;
            scanf("%d", &bid_amount);

            place_bid(bidders, items, item_id, bid_amount);

            break;

        case 2:
            display_items(items);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}