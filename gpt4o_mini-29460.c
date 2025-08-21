//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_USERS 100
#define MAX_AUCTIONS 100
#define MAX_BIDS 100

typedef struct {
    char username[50];
    float balance;
} User;

typedef struct {
    char item[50];
    float starting_price;
    float current_bid;
    int highest_bidder_index;
} Auction;

typedef struct {
    float bid_amount;
    int user_index;
} Bid;

User users[MAX_USERS];
Auction auctions[MAX_AUCTIONS];
Bid bids[MAX_BIDS];

int user_count = 0;
int auction_count = 0;
int bid_count = 0;

void add_user(const char* username, float initial_balance) {
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].username, username);
        users[user_count].balance = initial_balance;
        user_count++;
    } else {
        printf("User limit reached.\n");
    }
}

void create_auction(const char* item, float starting_price) {
    if (auction_count < MAX_AUCTIONS) {
        strcpy(auctions[auction_count].item, item);
        auctions[auction_count].starting_price = starting_price;
        auctions[auction_count].current_bid = starting_price;
        auctions[auction_count].highest_bidder_index = -1;
        auction_count++;
    } else {
        printf("Auction limit reached.\n");
    }
}

bool place_bid(int user_index, int auction_index, float bid_amount) {
    if (auction_index < 0 || auction_index >= auction_count) {
        printf("Invalid auction index.\n");
        return false;
    }
    if (user_index < 0 || user_index >= user_count) {
        printf("Invalid user index.\n");
        return false;
    }
    if (bid_amount <= auctions[auction_index].current_bid) {
        printf("Bid amount must be higher than current bid.\n");
        return false;
    }
    if (users[user_index].balance < bid_amount) {
        printf("Insufficient balance.\n");
        return false;
    }
    if (bid_count < MAX_BIDS) {
        bids[bid_count].bid_amount = bid_amount;
        bids[bid_count].user_index = user_index;
        bid_count++;

        // Update auction details
        auctions[auction_index].current_bid = bid_amount;
        auctions[auction_index].highest_bidder_index = user_index;
        users[user_index].balance -= bid_amount;
        printf("Bid placed successfully by %s on auction for '%s'. New current bid: %.2f\n",
               users[user_index].username, auctions[auction_index].item, bid_amount);
        return true;
    }
    return false;
}

void display_auctions() {
    for (int i = 0; i < auction_count; i++) {
        printf("Auction %d: Item: %s, Starting Price: %.2f, Current Bid: %.2f\n",
               i, auctions[i].item, auctions[i].starting_price, auctions[i].current_bid);
        if (auctions[i].highest_bidder_index != -1) {
            printf("  Highest Bidder: %s\n", users[auctions[i].highest_bidder_index].username);
        }
    }
}

void display_users() {
    for (int i = 0; i < user_count; i++) {
        printf("User %d: %s, Balance: %.2f\n", i, users[i].username, users[i].balance);
    }
}

int main() {
    add_user("Alice", 1000.00);
    add_user("Bob", 500.00);
    create_auction("Vintage Watch", 200.00);
    create_auction("Antique Vase", 150.00);

    display_users();
    display_auctions();

    place_bid(0, 0, 250.00);
    place_bid(1, 0, 300.00);
    place_bid(0, 1, 180.00);
    
    display_auctions();
    display_users();

    return 0;
}