//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AUCTIONS 100
#define MAX_BIDDERS 20

typedef struct Auction {
    char name[20];
    int starting_price;
    int reserve_price;
    int current_bid;
    struct Bidder *bidders;
} Auction;

typedef struct Bidder {
    char name[20];
    int bid;
    struct Bidder *next;
} Bidder;

Auction auctions[MAX_AUCTIONS];
Bidder bidders[MAX_BIDDERS];

void initialize_auctions() {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        auctions[i].name[0] = '\0';
        auctions[i].starting_price = 0;
        auctions[i].reserve_price = 0;
        auctions[i].current_bid = 0;
        auctions[i].bidders = NULL;
    }
}

void initialize_bidders() {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].name[0] = '\0';
        bidders[i].bid = 0;
        bidders[i].next = NULL;
    }
}

void add_auction(char *name, int starting_price, int reserve_price) {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (auctions[i].name[0] == '\0') {
            strcpy(auctions[i].name, name);
            auctions[i].starting_price = starting_price;
            auctions[i].reserve_price = reserve_price;
            auctions[i].current_bid = 0;
            auctions[i].bidders = NULL;
            return;
        }
    }

    printf("Error: No more auctions can be added.\n");
}

void add_bidder(char *name, int bid) {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        if (bidders[i].name[0] == '\0') {
            strcpy(bidders[i].name, name);
            bidders[i].bid = bid;
            bidders[i].next = NULL;
            return;
        }
    }

    printf("Error: No more bidders can be added.\n");
}

void bid(char *name, int amount) {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (strcmp(auctions[i].name, name) == 0) {
            for (int j = 0; j < MAX_BIDDERS; j++) {
                if (strcmp(bidders[j].name, name) == 0) {
                    if (amount > bidders[j].bid) {
                        bidders[j].bid = amount;
                        auctions[i].current_bid = amount;
                        printf("Your bid has been updated to %d.\n", amount);
                        return;
                    } else {
                        printf("Your bid is not higher than the previous bid.\n");
                        return;
                    }
                }
            }

            printf("Error: You are not a bidder for this auction.\n");
            return;
        }
    }

    printf("Error: Auction not found.\n");
}

void close_auction(char *name) {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (strcmp(auctions[i].name, name) == 0) {
            auctions[i].name[0] = '\0';
            auctions[i].starting_price = 0;
            auctions[i].reserve_price = 0;
            auctions[i].current_bid = 0;
            auctions[i].bidders = NULL;
            return;
        }
    }

    printf("Error: Auction not found.\n");
}

int main() {
    initialize_auctions();
    initialize_bidders();

    add_auction("Luxury Car", 100000, 80000);
    add_auction("Rare Watch", 20000, 15000);
    add_bidder("John Doe", 12000);
    add_bidder("Jane Doe", 14000);
    bid("John Doe", 16000);
    close_auction("Luxury Car");

    return 0;
}