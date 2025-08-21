//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_BIDS 100
#define MAX_USERS 50
#define MAX_LENGTH 256

typedef struct {
    char username[MAX_LENGTH];
    float bid_amount;
} Bid;

typedef struct {
    char item_name[MAX_LENGTH];
    float starting_price;
    float reserve_price;
    Bid bids[MAX_BIDS];
    int bid_count;
    time_t auction_end_time;
} AuctionItem;

void create_auction(AuctionItem *item);
void place_bid(AuctionItem *item, const char *username, float bid_amount);
void display_auction(AuctionItem *item);
void check_auction_status(AuctionItem *item);
void print_winner(AuctionItem *item);

int main() {
    AuctionItem item;
    char command[MAX_LENGTH];
    
    printf("=== Cyberpunk Digital Auction System ===\n");
    printf("Welcome to the Neon Bazaar!\n");

    create_auction(&item);
    
    while (1) {
        printf("\nEnter command (bid/view/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(command, "bid") == 0) {
            char username[MAX_LENGTH];
            float bid_amount;
            
            printf("Enter your username: ");
            fgets(username, sizeof(username), stdin);
            username[strcspn(username, "\n")] = 0; // Remove trailing newline
            
            printf("Enter bid amount: ");
            scanf("%f", &bid_amount);
            getchar(); // Consume the newline character left by scanf
            
            place_bid(&item, username, bid_amount);
        } else if (strcmp(command, "view") == 0) {
            display_auction(&item);
        } else if (strcmp(command, "exit") == 0) {
            check_auction_status(&item);
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
        
        check_auction_status(&item);
    }
    
    return 0;
}

void create_auction(AuctionItem *item) {
    printf("Creating a new auction...\n");
    
    printf("Enter item name: ");
    fgets(item->item_name, sizeof(item->item_name), stdin);
    item->item_name[strcspn(item->item_name, "\n")] = 0; // Remove trailing newline
    
    printf("Enter starting price: ");
    scanf("%f", &item->starting_price);
    getchar(); // Consume the newline character left by scanf

    printf("Enter reserve price: ");
    scanf("%f", &item->reserve_price);
    getchar(); // Consume the newline character left by scanf

    item->bid_count = 0;
    item->auction_end_time = time(NULL) + 60; // 1 minute auction
    printf("Auction created for %s! Auction ends in 1 minute.\n", item->item_name);
}

void place_bid(AuctionItem *item, const char *username, float bid_amount) {
    if (time(NULL) >= item->auction_end_time) {
        printf("Auction has ended. No more bids can be placed.\n");
        return;
    }

    if (item->bid_count >= MAX_BIDS) {
        printf("Maximum number of bids reached.\n");
        return;
    }

    if (bid_amount <= item->starting_price) {
        printf("Bid must be higher than the starting price of %.2f.\n", item->starting_price);
        return;
    }

    item->bids[item->bid_count].bid_amount = bid_amount;
    strcpy(item->bids[item->bid_count].username, username);
    item->bid_count++;
    printf("Bid placed by %s: %.2f\n", username, bid_amount);
    
    item->starting_price = bid_amount; // Update starting price to the latest bid
}

void display_auction(AuctionItem *item) {
    printf("\n=== Auction Status ===\n");
    printf("Item: %s\n", item->item_name);
    printf("Current highest bid: %.2f by ", item->starting_price);
    
    if (item->bid_count > 0) {
        printf("%s\n", item->bids[item->bid_count - 1].username);
    } else {
        printf("No bids yet.\n");
    }
    
    double time_left = difftime(item->auction_end_time, time(NULL));
    if (time_left > 0) {
        printf("Time left: %.0f seconds\n", time_left);
    } else {
        printf("Auction has ended.\n");
        print_winner(item);
    }
}

void check_auction_status(AuctionItem *item) {
    if (time(NULL) >= item->auction_end_time) {
        printf("Attention: The auction for %s has ended! \n", item->item_name);
        print_winner(item);
        item->auction_end_time += 1; // Prevent reprinting
    }
}

void print_winner(AuctionItem *item) {
    if (item->bid_count == 0) {
        printf("No bids were placed. The auction for %s is cancelled.\n", item->item_name);
    } else {
        printf("The winner of %s is %s with a bid of %.2f!\n", item->item_name, item->bids[item->bid_count - 1].username, item->bids[item->bid_count - 1].bid_amount);
    }
}