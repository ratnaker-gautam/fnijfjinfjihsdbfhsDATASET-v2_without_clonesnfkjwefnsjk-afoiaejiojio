//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDS 100
#define MAX_USERS 100
#define MAX_ITEMS 50

typedef struct {
    char username[50];
    double bid;
} Bid;

typedef struct {
    char name[50];
    double starting_price;
    double current_price;
    int bids_count;
    Bid bids[MAX_BIDS];
    time_t end_time;
} AuctionItem;

typedef struct {
    char username[50];
} User;

int total_users = 0;
User users[MAX_USERS];
AuctionItem auction_items[MAX_ITEMS];
int total_items = 0;

void addUser(char* username) {
    if (total_users < MAX_USERS) {
        strcpy(users[total_users].username, username);
        total_users++;
        printf("User %s added successfully.\n", username);
    } else {
        printf("User limit reached.\n");
    }
}

void createAuctionItem(char* name, double starting_price, int duration_minutes) {
    if (total_items < MAX_ITEMS) {
        strcpy(auction_items[total_items].name, name);
        auction_items[total_items].starting_price = starting_price;
        auction_items[total_items].current_price = starting_price;
        auction_items[total_items].bids_count = 0;
        auction_items[total_items].end_time = time(NULL) + (duration_minutes * 60);
        total_items++;
        printf("Auction item %s created with starting price %.2f for %d minutes.\n", name, starting_price, duration_minutes);
    } else {
        printf("Auction item limit reached.\n");
    }
}

void placeBid(char* username, char* item_name, double bid_amount) {
    int i, j;
    for (i = 0; i < total_items; i++) {
        if (strcmp(auction_items[i].name, item_name) == 0) {
            if (auction_items[i].bids_count < MAX_BIDS) {
                if (bid_amount > auction_items[i].current_price) {
                    time_t now = time(NULL);
                    if (now < auction_items[i].end_time) {
                        strcpy(auction_items[i].bids[auction_items[i].bids_count].username, username);
                        auction_items[i].bids[auction_items[i].bids_count].bid = bid_amount;
                        auction_items[i].bids_count++;
                        auction_items[i].current_price = bid_amount;
                        printf("Bid of %.2f placed by %s on %s.\n", bid_amount, username, item_name);
                    } else {
                        printf("Cannot place bid, auction has ended for item %s.\n", item_name);
                    }
                } else {
                    printf("Bid must be higher than current price %.2f for item %s.\n", auction_items[i].current_price, item_name);
                }
            } else {
                printf("Maximum bids reached for item %s.\n", item_name);
            }
            return;
        }
    }
    printf("Auction item %s not found.\n", item_name);
}

void displayAuctionItems() {
    printf("\nAuction Items:\n");
    for (int i = 0; i < total_items; i++) {
        printf("Item: %s, Current Price: %.2f, Bids Count: %d\n", auction_items[i].name, auction_items[i].current_price, auction_items[i].bids_count);
    }
}

void endAuction() {
    for (int i = 0; i < total_items; i++) {
        if (time(NULL) >= auction_items[i].end_time) {
            if (auction_items[i].bids_count > 0) {
                printf("Auction for %s ended. Winner: %s at price %.2f\n", auction_items[i].name, auction_items[i].bids[auction_items[i].bids_count - 1].username, auction_items[i].current_price);
            } else {
                printf("Auction for %s ended. No bids placed.\n", auction_items[i].name);
            }
            // Reset auction item
            auction_items[i].bids_count = 0;
            auction_items[i].current_price = auction_items[i].starting_price;
            // Move last auction item to end of the list and decrement total_items
            auction_items[i] = auction_items[total_items - 1];
            total_items--;
            i--; // Check new item at this index again
        }
    }
}

int main() {
    addUser("Alice");
    addUser("Bob");
    createAuctionItem("Antique Vase", 50.0, 1); // Auction for 1 minute
    createAuctionItem("Vintage Car", 15000.0, 2); // Auction for 2 minutes
    
    placeBid("Alice", "Antique Vase", 60.0);
    placeBid("Bob", "Antique Vase", 70.0);
    placeBid("Alice", "Vintage Car", 16000.0);

    while (total_items > 0) {
        displayAuctionItems();
        endAuction();
        sleep(1); // Wait for a second to simulate time passing
    }
    
    printf("All auctions have ended.\n");

    return 0;
}