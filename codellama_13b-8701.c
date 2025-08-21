//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_AUCTIONS 100
#define MAX_BIDS 100

// Structures to store information about auctions and bids
typedef struct {
    char name[20];
    int starting_price;
    int reserve_price;
    int current_price;
    int highest_bidder;
    int highest_bid;
} Auction;

typedef struct {
    int auction_id;
    int bidder_id;
    int bid_amount;
} Bid;

// Function to read and process user input
void read_input(int *auction_id, int *bid_amount) {
    printf("Enter the auction ID: ");
    scanf("%d", auction_id);
    printf("Enter your bid amount: ");
    scanf("%d", bid_amount);
}

// Function to check if a bid is valid
int is_valid_bid(Bid *bid, Auction *auction) {
    if (bid->bid_amount < auction->starting_price) {
        printf("Your bid must be at least %d!\n", auction->starting_price);
        return 0;
    }
    if (bid->bid_amount < auction->reserve_price) {
        printf("Your bid must be at least %d!\n", auction->reserve_price);
        return 0;
    }
    if (bid->bid_amount <= auction->current_price) {
        printf("Your bid must be higher than the current price!\n");
        return 0;
    }
    return 1;
}

// Function to process a bid
void process_bid(Bid *bid, Auction *auction) {
    auction->current_price = bid->bid_amount;
    auction->highest_bidder = bid->bidder_id;
    auction->highest_bid = bid->bid_amount;
}

// Function to print the auction results
void print_auction_results(Auction *auction) {
    printf("The auction results are: \n");
    printf("Highest bidder: %d\n", auction->highest_bidder);
    printf("Highest bid: %d\n", auction->highest_bid);
    printf("Auction ended at: %d\n", auction->current_price);
}

int main() {
    Auction auctions[MAX_AUCTIONS];
    Bid bids[MAX_BIDS];
    int auction_id, bid_amount, num_auctions, num_bids;

    // Initialize auctions and bids
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        auctions[i].name[0] = '\0';
        auctions[i].starting_price = 0;
        auctions[i].reserve_price = 0;
        auctions[i].current_price = 0;
        auctions[i].highest_bidder = -1;
        auctions[i].highest_bid = -1;
    }
    for (int i = 0; i < MAX_BIDS; i++) {
        bids[i].auction_id = -1;
        bids[i].bidder_id = -1;
        bids[i].bid_amount = -1;
    }

    // Read number of auctions and bids
    printf("Enter the number of auctions: ");
    scanf("%d", &num_auctions);
    printf("Enter the number of bids: ");
    scanf("%d", &num_bids);

    // Read auction information
    for (int i = 0; i < num_auctions; i++) {
        printf("Enter auction name: ");
        scanf("%s", auctions[i].name);
        printf("Enter starting price: ");
        scanf("%d", &auctions[i].starting_price);
        printf("Enter reserve price: ");
        scanf("%d", &auctions[i].reserve_price);
        auctions[i].current_price = auctions[i].starting_price;
        auctions[i].highest_bidder = -1;
        auctions[i].highest_bid = -1;
    }

    // Read bid information
    for (int i = 0; i < num_bids; i++) {
        read_input(&bid_amount, &auction_id);
        if (auction_id >= 0 && auction_id < num_auctions) {
            bids[i].auction_id = auction_id;
            bids[i].bidder_id = i;
            bids[i].bid_amount = bid_amount;
        } else {
            printf("Invalid auction ID!\n");
        }
    }

    // Process bids
    for (int i = 0; i < num_bids; i++) {
        if (is_valid_bid(&bids[i], &auctions[bids[i].auction_id])) {
            process_bid(&bids[i], &auctions[bids[i].auction_id]);
        }
    }

    // Print auction results
    for (int i = 0; i < num_auctions; i++) {
        print_auction_results(&auctions[i]);
    }

    return 0;
}