//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_USERS 100
#define MAX_ITEMS 50
#define MAX_BIDS 200
#define ITEM_NAME_LENGTH 50
#define USER_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float starting_price;
    float current_price;
    int bids_count;
    char highest_bidder[USER_NAME_LENGTH];
    time_t auction_end_time;
} AuctionItem;

typedef struct {
    char username[USER_NAME_LENGTH];
    float balance;
} User;

AuctionItem auction_items[MAX_ITEMS];
User users[MAX_USERS];
int item_count = 0;
int user_count = 0;

void add_user(const char *username, float initial_balance) {
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].username, username);
        users[user_count].balance = initial_balance;
        user_count++;
    } else {
        printf("User limit reached.\n");
    }
}

void add_auction_item(const char *item_name, float starting_price, int duration_seconds) {
    if (item_count < MAX_ITEMS) {
        strcpy(auction_items[item_count].name, item_name);
        auction_items[item_count].starting_price = starting_price;
        auction_items[item_count].current_price = starting_price;
        auction_items[item_count].bids_count = 0;
        auction_items[item_count].auction_end_time = time(NULL) + duration_seconds;
        auction_items[item_count].highest_bidder[0] = '\0';
        item_count++;
    } else {
        printf("Auction items limit reached.\n");
    }
}

int place_bid(int item_index, const char *username, float bid_amount) {
    if (item_index < 0 || item_index >= item_count) {
        printf("Invalid item index.\n");
        return -1;
    }
    if (time(NULL) >= auction_items[item_index].auction_end_time) {
        printf("Auction for %s has ended.\n", auction_items[item_index].name);
        return -1;
    }
    
    User *bidder = NULL;
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            bidder = &users[i];
            break;
        }
    }
    
    if (!bidder) {
        printf("No user with username %s.\n", username);
        return -1;
    }
    
    if (bid_amount <= auction_items[item_index].current_price) {
        printf("Bid amount must be higher than current price.\n");
        return -1;
    }
    
    if (bid_amount > bidder->balance) {
        printf("Bid amount exceeds user's balance.\n");
        return -1;
    }
    
    auction_items[item_index].current_price = bid_amount;
    strcpy(auction_items[item_index].highest_bidder, username);
    auction_items[item_index].bids_count++;
    bidder->balance -= bid_amount;
    
    printf("Bid placed successfully! %s is the highest bidder for %s at %.2f.\n", username, auction_items[item_index].name, bid_amount);
    return 0;
}

void print_auction_items() {
    printf("\nCurrent Auction Items:\n");
    for (int i = 0; i < item_count; i++) {
        printf("Item %d: %s\n", i, auction_items[i].name);
        printf("Starting Price: %.2f\n", auction_items[i].starting_price);
        printf("Current Price: %.2f\n", auction_items[i].current_price);
        printf("Highest Bidder: %s\n", auction_items[i].highest_bidder[0] ? auction_items[i].highest_bidder : "No bids yet");
        printf("Auction Ends In: %ld seconds\n", auction_items[i].auction_end_time - time(NULL));
        printf("-------------------------------------\n");
    }
}

void cleanup_ended_auctions() {
    time_t now = time(NULL);
    for (int i = 0; i < item_count; i++) {
        if (now >= auction_items[i].auction_end_time) {
            printf("Auction for %s has ended. Final Price: %.2f, Winner: %s\n", auction_items[i].name, auction_items[i].current_price, auction_items[i].highest_bidder);
            // Remove ended auction item by shifting
            for (int j = i; j < item_count - 1; j++) {
                auction_items[j] = auction_items[j + 1];
            }
            item_count--;
            i--; // Adjust index after removal
        }
    }
}

int main() {
    add_user("Alice", 1000);
    add_user("Bob", 500);
    add_user("Charlie", 750);
    
    add_auction_item("Antique Vase", 200.0, 30);
    add_auction_item("Vintage Car", 15000.0, 60);
    
    print_auction_items();

    place_bid(0, "Alice", 250.0);
    place_bid(0, "Bob", 300.0);
    place_bid(1, "Charlie", 16000.0);
    sleep(35); // Simulate time passing
    
    cleanup_ended_auctions();
    print_auction_items(); // Display remaining items (if any)

    return 0;
}