//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 10

struct item {
    char name[50];
    int value;
    int current_bid;
    int highest_bidder;
};

struct bidder {
    char name[50];
    int id;
    int balance;
};

int main() {
    srand(time(NULL));

    struct item items[MAX_ITEMS];
    struct bidder bidders[MAX_BIDDERS];
    int num_items = 0;
    int num_bidders = 0;

    // Initialize items
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].value = rand() % 1000 + 1;
        items[i].current_bid = 0;
        items[i].highest_bidder = -1;
    }

    // Initialize bidders
    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].id = i + 1;
        bidders[i].balance = rand() % 1000 + 1;
    }

    while (num_items < MAX_ITEMS) {
        printf("Enter name of item (or 'done' to finish): ");
        scanf("%s", items[num_items].name);

        if (strcmp(items[num_items].name, "done") == 0) {
            break;
        }

        items[num_items].current_bid = items[num_items].value;
        items[num_items].highest_bidder = -1;
        num_items++;
    }

    while (num_bidders < MAX_BIDDERS) {
        printf("Enter name of bidder (or 'done' to finish): ");
        scanf("%s", bidders[num_bidders].name);

        if (strcmp(bidders[num_bidders].name, "done") == 0) {
            break;
        }

        num_bidders++;
    }

    // Start auction
    for (int i = 0; i < num_items; i++) {
        int highest_bid = items[i].value;
        int highest_bidder_id = -1;

        for (int j = 0; j < num_bidders; j++) {
            if (bidders[j].balance >= items[i].current_bid) {
                if (bidders[j].balance > highest_bid) {
                    highest_bid = bidders[j].balance;
                    highest_bidder_id = j;
                }
            }
        }

        if (highest_bidder_id!= -1) {
            items[i].current_bid = highest_bid;
            items[i].highest_bidder = highest_bidder_id;
            bidders[highest_bidder_id].balance -= highest_bid;
        }
    }

    // Print results
    printf("\nAuction results:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - $%d - won by bidder %d\n", items[i].name, items[i].current_bid, items[i].highest_bidder);
    }

    return 0;
}