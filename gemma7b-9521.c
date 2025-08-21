//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_AUCTIONS 10
#define MAX_BIDDERS 5

typedef struct Auction {
    char name[20];
    int start_price;
    int current_price;
    int num_bids;
    struct Bidder *bidders;
} Auction;

typedef struct Bidder {
    char name[20];
    int bid_amount;
    struct Bidder *next;
} Bidder;

Auction auctions[MAX_AUCTIONS];
Bidder bidders[MAX_BIDDERS];

void initialize_auctions() {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        auctions[i].name[0] = '\0';
        auctions[i].start_price = 0;
        auctions[i].current_price = 0;
        auctions[i].num_bids = 0;
        auctions[i].bidders = NULL;
    }
}

void initialize_bidders() {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].name[0] = '\0';
        bidders[i].bid_amount = 0;
        bidders[i].next = NULL;
    }
}

void add_auction(char *name, int start_price) {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (auctions[i].name[0] == '\0') {
            strcpy(auctions[i].name, name);
            auctions[i].start_price = start_price;
            auctions[i].current_price = start_price;
            auctions[i].num_bids = 0;
            auctions[i].bidders = NULL;
            return;
        }
    }

    printf("Error: No more auctions available.\n");
}

void add_bidder(char *name, int bid_amount) {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        if (bidders[i].name[0] == '\0') {
            strcpy(bidders[i].name, name);
            bidders[i].bid_amount = bid_amount;
            bidders[i].next = NULL;
            return;
        }
    }

    printf("Error: No more bidders available.\n");
}

void bid(char *auction_name, char *bidder_name, int bid_amount) {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (strcmp(auctions[i].name, auction_name) == 0) {
            for (int j = 0; j < MAX_BIDDERS; j++) {
                if (strcmp(bidders[j].name, bidder_name) == 0) {
                    if (bidders[j].bid_amount > auctions[i].current_price) {
                        auctions[i].current_price = bidders[j].bid_amount;
                        auctions[i].num_bids++;
                        return;
                    }
                }
            }

            printf("Error: Bid not accepted.\n");
        }
    }

    printf("Error: Auction not found.\n");
}

void list_auctions() {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (auctions[i].name[0] != '\0') {
            printf("Auction: %s, Start Price: %d, Current Price: %d, Number of Bids: %d\n", auctions[i].name, auctions[i].start_price, auctions[i].current_price, auctions[i].num_bids);
        }
    }
}

void list_bidders() {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        if (bidders[i].name[0] != '\0') {
            printf("Bidder: %s, Bid Amount: %d\n", bidders[i].name, bidders[i].bid_amount);
        }
    }
}

int main() {
    initialize_auctions();
    initialize_bidders();

    add_auction("The Diamond Ring", 1000);
    add_auction("The Golden Clock", 2000);
    add_bidder("John Doe", 1500);
    add_bidder("Jane Doe", 1700);
    add_bidder("Peter Pan", 1800);

    bid("The Diamond Ring", "John Doe", 1600);
    bid("The Golden Clock", "Jane Doe", 1900);

    list_auctions();
    list_bidders();

    return 0;
}