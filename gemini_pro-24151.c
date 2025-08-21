//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100

typedef struct {
    char name[50];
    int price;
} Item;

typedef struct {
    char name[50];
    int amount;
} Bid;

int main() {
    // Create an array of items to be auctioned
    Item items[MAX_ITEMS];

    // Create an array of bids for each item
    Bid bids[MAX_ITEMS][MAX_BIDS];

    // Initialize the items and bids
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "Item ");
        items[i].price = 0;

        for (int j = 0; j < MAX_BIDS; j++) {
            strcpy(bids[i][j].name, "Bidder ");
            bids[i][j].amount = 0;
        }
    }

    // Get the number of items to be auctioned
    int num_items;
    printf("Enter the number of items to be auctioned: ");
    scanf("%d", &num_items);

    // Get the details of each item
    for (int i = 0; i < num_items; i++) {
        printf("Enter the name of item %d: ", i + 1);
        scanf(" %s", items[i].name);

        printf("Enter the starting price of item %d: ", i + 1);
        scanf(" %d", &items[i].price);
    }

    // Get the number of bids for each item
    int num_bids[MAX_ITEMS];
    for (int i = 0; i < num_items; i++) {
        printf("Enter the number of bids for item %d: ", i + 1);
        scanf(" %d", &num_bids[i]);
    }

    // Get the details of each bid
    for (int i = 0; i < num_items; i++) {
        for (int j = 0; j < num_bids[i]; j++) {
            printf("Enter the name of bidder %d for item %d: ", j + 1, i + 1);
            scanf(" %s", bids[i][j].name);

            printf("Enter the amount of bid %d for item %d: ", j + 1, i + 1);
            scanf(" %d", &bids[i][j].amount);
        }
    }

    // Find the highest bid for each item
    for (int i = 0; i < num_items; i++) {
        int highest_bid = 0;
        char highest_bidder[50];

        for (int j = 0; j < num_bids[i]; j++) {
            if (bids[i][j].amount > highest_bid) {
                highest_bid = bids[i][j].amount;
                strcpy(highest_bidder, bids[i][j].name);
            }
        }

        printf("The highest bid for item %s is %d by %s.\n", items[i].name, highest_bid, highest_bidder);
    }

    return 0;
}