//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100
#define ITEM_NAME_LEN 50
#define USER_NAME_LEN 50

typedef struct {
    int id;
    char name[ITEM_NAME_LEN];
    double starting_price;
    double highest_bid;
    char highest_bidder[USER_NAME_LEN];
    time_t end_time;
    int active;
} AuctionItem;

typedef struct {
    AuctionItem items[MAX_ITEMS];
    int item_count;
} AuctionSystem;

void initialize_auction(AuctionSystem *system) {
    system->item_count = 0;
}

void add_item(AuctionSystem *system, char *name, double starting_price, int duration) {
    AuctionItem *item = &system->items[system->item_count++];
    item->id = system->item_count;
    strncpy(item->name, name, ITEM_NAME_LEN);
    item->starting_price = starting_price;
    item->highest_bid = starting_price;
    item->active = 1;
    time(&item->end_time);
    item->end_time += duration;
    printf("Auction item \"%s\" added with starting price %.2f.\n", item->name, item->starting_price);
}

void display_items(AuctionSystem *system) {
    printf("Active Auction Items:\n");
    for (int i = 0; i < system->item_count; i++) {
        AuctionItem item = system->items[i];
        if (item.active) {
            printf("Item ID: %d\nName: %s\nCurrent bid: %.2f\nHighest bidder: %s\nTime left: %ld seconds\n\n",
                   item.id, item.name, item.highest_bid, item.highest_bidder, item.end_time - time(NULL));
        }
    }
}

int place_bid(AuctionSystem *system, int item_id, char *bidder_name, double bid_amount) {
    if (item_id <= 0 || item_id > system->item_count) {
        printf("Invalid item ID.\n");
        return -1;
    }

    AuctionItem *item = &system->items[item_id - 1];
    if (!item->active) {
        printf("Item is no longer active.\n");
        return -1;
    }
  
    time_t current_time;
    time(&current_time);
  
    if (current_time > item->end_time) {
        printf("Bidding time has ended for item \"%s\".\n", item->name);
        item->active = 0;
        return -1;
    }

    if (bid_amount <= item->highest_bid) {
        printf("Bid amount must be higher than the current bid.\n");
        return -1;
    }

    item->highest_bid = bid_amount;
    strncpy(item->highest_bidder, bidder_name, USER_NAME_LEN);
    printf("Bid of %.2f placed on item \"%s\" by \"%s\".\n", bid_amount, item->name, bidder_name);
    return 0;
}

void close_auction_item(AuctionSystem *system, int item_id) {
    if (item_id <= 0 || item_id > system->item_count) {
        printf("Invalid item ID.\n");
        return;
    }

    AuctionItem *item = &system->items[item_id - 1];
    if (item->active) {
        item->active = 0;
        printf("Auction for item \"%s\" is closed. Final bidder: %s at %.2f.\n", item->name, item->highest_bidder, item->highest_bid);
    } else {
        printf("Item \"%s\" is already closed.\n", item->name);
    }
}

int main() {
    AuctionSystem auction_system;
    initialize_auction(&auction_system);

    add_item(&auction_system, "Vintage Painting", 100.0, 60);
    add_item(&auction_system, "Antique Vase", 50.0, 120);
    
    display_items(&auction_system);
    
    place_bid(&auction_system, 1, "Alice", 150.0);
    place_bid(&auction_system, 1, "Bob", 200.0);
    place_bid(&auction_system, 2, "Charlie", 80.0);
    
    display_items(&auction_system);
    
    sleep(1); // Simulate time delay
    close_auction_item(&auction_system, 1);
    close_auction_item(&auction_system, 2);
    
    display_items(&auction_system);

    return 0;
}