//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100

// Structure to hold information about an item
typedef struct {
    char name[100];
    int starting_price;
    int current_price;
    int highest_bidder;
} item_t;

// Structure to hold information about a bidder
typedef struct {
    char name[100];
    int balance;
} bidder_t;

// Function to initialize the auction
void init_auction(item_t items[], bidder_t bidders[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].starting_price = rand() % 100;
        items[i].current_price = items[i].starting_price;
        items[i].highest_bidder = -1;
    }

    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].balance = rand() % 1000;
    }
}

// Function to place a bid
void place_bid(item_t items[], bidder_t bidders[], int item_index, int bidder_index, int amount) {
    if (items[item_index].current_price <= amount && amount > items[item_index].highest_bidder) {
        items[item_index].current_price = amount;
        items[item_index].highest_bidder = bidder_index;
    }
}

// Function to display the current state of the auction
void display_auction(item_t items[], bidder_t bidders[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item %d: %s\n", i, items[i].name);
        printf("Starting price: $%d\n", items[i].starting_price);
        printf("Current price: $%d\n", items[i].current_price);
        printf("Highest bidder: %d\n\n", items[i].highest_bidder);
    }

    for (int i = 0; i < MAX_BIDDERS; i++) {
        printf("Bidder %d: $%d\n", i, bidders[i].balance);
    }
}

int main() {
    srand(time(NULL));

    item_t items[MAX_ITEMS];
    bidder_t bidders[MAX_BIDDERS];

    init_auction(items, bidders);

    int choice;
    do {
        printf("1. Place a bid\n");
        printf("2. Display current state of the auction\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the index of the item you want to bid on: ");
                int item_index;
                scanf("%d", &item_index);

                printf("Enter the index of the bidder (yourself): ");
                int bidder_index;
                scanf("%d", &bidder_index);

                printf("Enter your bid amount: ");
                int amount;
                scanf("%d", &amount);

                place_bid(items, bidders, item_index, bidder_index, amount);
                break;

            case 2:
                display_auction(items, bidders);
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}