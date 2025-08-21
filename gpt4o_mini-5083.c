//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float starting_price;
    float current_bid;
    char highest_bidder[MAX_NAME_LENGTH];
    int bid_count;
} AuctionItem;

typedef struct {
    char bidder_name[MAX_NAME_LENGTH];
    float bid_amount;
} Bid;

AuctionItem auction_items[MAX_ITEMS];
Bid bids[MAX_ITEMS][MAX_BIDS]; // Each item can have multiple bids
int item_count = 0;

void add_auction_item(char *name, float starting_price) {
    if (item_count < MAX_ITEMS) {
        strcpy(auction_items[item_count].name, name);
        auction_items[item_count].starting_price = starting_price;
        auction_items[item_count].current_bid = starting_price;
        auction_items[item_count].bid_count = 0;
        strcpy(auction_items[item_count].highest_bidder, "None");
        item_count++;
    } else {
        printf("Error: Maximum items limit reached!\n");
    }
}

void place_bid(int item_index, char *bidder_name, float bid_amount) {
    if (item_index >= 0 && item_index < item_count) {
        if (bid_amount > auction_items[item_index].current_bid) {
            if (auction_items[item_index].bid_count < MAX_BIDS) {
                strcpy(bids[item_index][auction_items[item_index].bid_count].bidder_name, bidder_name);
                bids[item_index][auction_items[item_index].bid_count].bid_amount = bid_amount;
                auction_items[item_index].current_bid = bid_amount;
                strcpy(auction_items[item_index].highest_bidder, bidder_name);
                auction_items[item_index].bid_count++;
                printf("Bid placed successfully by %s for item '%s'. New bid amount: %.2f\n",
                        bidder_name, auction_items[item_index].name, bid_amount);
            } else {
                printf("Error: Maximum bids for this item reached.\n");
            }
        } else {
            printf("Bid must be greater than current bid (%.2f).\n", auction_items[item_index].current_bid);
        }
    } else {
        printf("Error: Invalid item index.\n");
    }
}

void display_auction_items() {
    printf("\n---- Auction Items ----\n");
    for (int i = 0; i < item_count; i++) {
        printf("Item %d: %s - Starting Price: %.2f - Current Bid: %.2f - Highest Bidder: %s\n",
                i, auction_items[i].name, auction_items[i].starting_price,
                auction_items[i].current_bid, auction_items[i].highest_bidder);
    }
}

void display_bids(int item_index) {
    if (item_index >= 0 && item_index < item_count) {
        printf("\nBids for item '%s':\n", auction_items[item_index].name);
        for (int i = 0; i < auction_items[item_index].bid_count; i++) {
            printf("Bid %d: %s - Amount: %.2f\n",
                    i + 1, bids[item_index][i].bidder_name, bids[item_index][i].bid_amount);
        }
    } else {
        printf("Error: Invalid item index.\n");
    }
}

int main() {
    add_auction_item("Antique Vase", 100.00);
    add_auction_item("Vintage Guitar", 300.00);
    add_auction_item("Rare Coin", 50.00);

    int choice;
    char bidder_name[MAX_NAME_LENGTH];
    float bid_amount;
    int item_index;

    while (1) {
        printf("\n---- Digital Auction System ----\n");
        printf("1. Display Auction Items\n");
        printf("2. Place a Bid\n");
        printf("3. View Bids for an Item\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_auction_items();
                break;
            case 2:
                printf("Enter bidder name: ");
                scanf("%s", bidder_name);
                printf("Enter item index to bid on: ");
                scanf("%d", &item_index);
                printf("Enter bid amount: ");
                scanf("%f", &bid_amount);
                place_bid(item_index, bidder_name, bid_amount);
                break;
            case 3:
                printf("Enter item index to view bids: ");
                scanf("%d", &item_index);
                display_bids(item_index);
                break;
            case 4:
                printf("Exiting the auction system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}