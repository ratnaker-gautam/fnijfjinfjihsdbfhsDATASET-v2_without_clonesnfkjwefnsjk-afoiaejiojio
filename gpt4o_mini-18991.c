//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_ITEMS 50
#define MAX_BIDS 100

typedef struct {
    char name[50];
    double starting_price;
    double highest_bid;
    char highest_bidder[50];
    int active;
} Item;

typedef struct {
    char username[50];
    double balance;
} User;

User users[MAX_USERS];
Item items[MAX_ITEMS];
int user_count = 0;
int item_count = 0;

void add_user(char *username, double initial_balance) {
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].username, username);
        users[user_count].balance = initial_balance;
        user_count++;
        printf("User %s added successfully with a balance of %.2f\n", username, initial_balance);
    } else {
        printf("Unable to add user. Max user limit reached.\n");
    }
}

void add_item(char *name, double starting_price) {
    if (item_count < MAX_ITEMS) {
        strcpy(items[item_count].name, name);
        items[item_count].starting_price = starting_price;
        items[item_count].highest_bid = starting_price;
        strcpy(items[item_count].highest_bidder, "None");
        items[item_count].active = 1;
        item_count++;
        printf("Item %s added successfully with a starting price of %.2f\n", name, starting_price);
    } else {
        printf("Unable to add item. Max item limit reached.\n");
    }
}

void place_bid(char *username, char *item_name, double bid_amount) {
    int item_index = -1;
    for (int i = 0; i < item_count; i++) {
        if (strcmp(items[i].name, item_name) == 0 && items[i].active) {
            item_index = i;
            break;
        }
    }

    if (item_index == -1) {
        printf("Item not found or not active.\n");
        return;
    }

    for (int j = 0; j < user_count; j++) {
        if (strcmp(users[j].username, username) == 0) {
            if (bid_amount <= items[item_index].highest_bid) {
                printf("Bid amount must be higher than the current highest bid of %.2f\n", items[item_index].highest_bid);
                return;
            }
            if (users[j].balance < bid_amount) {
                printf("Insufficient balance to place this bid!\n");
                return;
            }

            // Update user balance and item highest bid
            users[j].balance -= bid_amount;
            items[item_index].highest_bid = bid_amount;
            strcpy(items[item_index].highest_bidder, username);
            printf("Bid placed! User %s successfully bid %.2f on item %s.\n", username, bid_amount, item_name);
            return;
        }
    }

    printf("User not found.\n");
}

void end_auction(char *item_name) {
    int item_index = -1;
    for (int i = 0; i < item_count; i++) {
        if (strcmp(items[i].name, item_name) == 0) {
            item_index = i;
            break;
        }
    }

    if (item_index == -1 || !items[item_index].active) {
        printf("Item not found or already ended.\n");
        return;
    }

    printf("Auction for item %s has ended. ", items[item_index].name);
    if (strcmp(items[item_index].highest_bidder, "None") == 0) {
        printf("No bids were placed.\n");
    } else {
        printf("Winner: %s with a bid of %.2f\n", items[item_index].highest_bidder, items[item_index].highest_bid);
        // Transfer item logic could be extended here
    }
    items[item_index].active = 0; // Mark item as inactive
}

void show_active_items() {
    printf("Active auction items:\n");
    for (int i = 0; i < item_count; i++) {
        if (items[i].active) {
            printf("Item: %s, Starting Price: %.2f, Current Highest Bid: %.2f, Highest Bidder: %s\n",
                   items[i].name,
                   items[i].starting_price,
                   items[i].highest_bid,
                   items[i].highest_bidder);
        }
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    // Sample data: Creating users and auction items
    add_user("Alice", 500.00);
    add_user("Bob", 300.00);
    add_user("Charlie", 1000.00);

    add_item("Antique Vase", 100.00);
    add_item("Vintage Guitar", 150.00);
    add_item("Painting", 200.00);

    show_active_items();

    // Users placing bids
    place_bid("Alice", "Antique Vase", 120.00);
    place_bid("Bob", "Antique Vase", 130.00);
    place_bid("Charlie", "Vintage Guitar", 160.00);
    place_bid("Alice", "Painting", 220.00);
    place_bid("Bob", "Antique Vase", 140.00);

    show_active_items();

    // Ending auction
    end_auction("Antique Vase");
    end_auction("Painting");

    return 0;
}