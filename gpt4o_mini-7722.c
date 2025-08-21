//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100
#define NAME_LENGTH 50
#define DESCRIPTION_LENGTH 200

typedef struct {
    char name[NAME_LENGTH];
    char description[DESCRIPTION_LENGTH];
    float starting_price;
    float highest_bid;
    int highest_bidder_id;
    int auction_end_time;
    int sold;
} AuctionItem;

typedef struct {
    char username[NAME_LENGTH];
    int user_id;
} User;

void display_item(AuctionItem item);
void place_bid(User users[], int num_users, AuctionItem *item, int user_id, float bid_amount);
void list_auction_items(AuctionItem items[], int num_items);
void check_auction_status(AuctionItem items[], int num_items);
void end_auction(AuctionItem *item);
void start_auction(AuctionItem *item);

int main() {
    User users[MAX_ITEMS];
    AuctionItem items[MAX_ITEMS];
    int num_users = 0;
    int num_items = 0;
    int choice, user_id, item_id;
    float bid_amount;

    strcpy(users[num_users].username, "Alice");
    users[num_users].user_id = num_users + 1;
    num_users++;

    strcpy(users[num_users].username, "Bob");
    users[num_users].user_id = num_users + 1;
    num_users++;

    // Example auction items
    strcpy(items[num_items].name, "Vintage Clock");
    strcpy(items[num_items].description, "A beautiful antique clock from the 1800s.");
    items[num_items].starting_price = 100.0;
    items[num_items].highest_bid = 0.0;
    items[num_items].highest_bidder_id = -1;
    items[num_items].auction_end_time = time(NULL) + 60; // auction will last for 60 seconds
    items[num_items].sold = 0;
    num_items++;

    strcpy(items[num_items].name, "Rare Coin");
    strcpy(items[num_items].description, "A rare coin from the Roman Empire.");
    items[num_items].starting_price = 50.0;
    items[num_items].highest_bid = 0.0;
    items[num_items].highest_bidder_id = -1;
    items[num_items].auction_end_time = time(NULL) + 60; // auction will last for 60 seconds
    items[num_items].sold = 0;
    num_items++;

    while (1) {
        printf("\nDigital Auction System\n");
        printf("1. List Auction Items\n");
        printf("2. Place a Bid\n");
        printf("3. Check Auction Status\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                list_auction_items(items, num_items);
                break;
            case 2:
                printf("Enter your user ID: ");
                scanf("%d", &user_id);
                printf("Enter the item ID to bid on: ");
                scanf("%d", &item_id);
                printf("Enter your bid amount: ");
                scanf("%f", &bid_amount);
                place_bid(users, num_users, &items[item_id - 1], user_id, bid_amount);
                break;
            case 3:
                check_auction_status(items, num_items);
                break;
            case 4:
                printf("Exiting the Auction System...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}

void display_item(AuctionItem item) {
    printf("Item: %s\n", item.name);
    printf("Description: %s\n", item.description);
    printf("Starting Price: $%.2f\n", item.starting_price);
    printf("Current Highest Bid: $%.2f by User ID: %d\n", item.highest_bid, item.highest_bidder_id);
    printf("Auction Ends In: %d seconds\n", item.auction_end_time - time(NULL));
    printf("\n");
}

void place_bid(User users[], int num_users, AuctionItem *item, int user_id, float bid_amount) {
    if (item->sold) {
        printf("The auction for %s has already ended.\n", item->name);
        return;
    }

    if (time(NULL) > item->auction_end_time) {
        printf("Auction has ended for %s. You cannot place a bid.\n", item->name);
        return;
    }

    if (bid_amount <= item->highest_bid && item->highest_bid != 0) {
        printf("Your bid must be higher than the current highest bid.\n");
        return;
    }

    if (bid_amount < item->starting_price) {
        printf("Your bid must be at least the starting price of $%.2f.\n", item->starting_price);
        return;
    }

    item->highest_bid = bid_amount;
    item->highest_bidder_id = user_id;
    printf("Bid of $%.2f placed by User ID: %d on item: %s\n", bid_amount, user_id, item->name);
}

void list_auction_items(AuctionItem items[], int num_items) {
    printf("\nAvailable Auction Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("ID: %d\n", i + 1);
        display_item(items[i]);
    }
}

void check_auction_status(AuctionItem items[], int num_items) {
    printf("\nChecking Auction Status...\n");
    for (int i = 0; i < num_items; i++) {
        if (time(NULL) > items[i].auction_end_time && !items[i].sold) {
            end_auction(&items[i]);
        }
        display_item(items[i]);
    }
}

void end_auction(AuctionItem *item) {
    printf("Auction for %s has ended.\n", item->name);
    item->sold = 1;
    if (item->highest_bidder_id != -1) {
        printf("Item sold to User ID: %d for $%.2f.\n", item->highest_bidder_id, item->highest_bid);
    } else {
        printf("No bids placed. Item not sold.\n");
    }
}