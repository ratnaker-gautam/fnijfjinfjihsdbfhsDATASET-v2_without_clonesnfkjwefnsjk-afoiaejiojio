//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_AUCTIONS 5
#define MAX_BID 50

struct bidder {
    char name[50];
    int bid;
};

struct auction {
    char item[50];
    int min_bid;
    int current_bid;
    int num_bidders;
    struct bidder bidders[MAX_BIDDERS];
};

void print_menu();
void register_bidder(struct auction* auction);
void place_bid(struct auction* auction);
void auction_close(struct auction* auction);

int main() {
    srand(time(NULL));
    int auctions_num;
    printf("Welcome to 221B Baker Street Digital Auction System!\n");
    printf("-----------------------------------------------\n");
    printf("Enter the number of auctions: ");
    scanf("%d", &auctions_num);

    struct auction auctions[auctions_num];

    for (int i = 0; i < auctions_num; i++) {
        printf("\nAuction %d:\n", i + 1);
        strcpy(auctions[i].item, "Unknown item");
        auctions[i].min_bid = rand() % MAX_BID + 1;
        auctions[i].current_bid = auctions[i].min_bid;
        auctions[i].num_bidders = 0;
        register_bidder(&auctions[i]);
    }

    for (int i = 0; i < auctions_num; i++) {
        printf("\nAuction %d:\n", i + 1);
        printf("Item: %s\n", auctions[i].item);
        printf("Minimum bid: %d\n", auctions[i].min_bid);
        printf("Current bid: %d\n", auctions[i].current_bid);
        printf("Number of bidders: %d\n", auctions[i].num_bidders);

        place_bid(&auctions[i]);
        auction_close(&auctions[i]);
    }

    return 0;
}

void print_menu() {
    printf("\n1. Register as a bidder\n");
    printf("2. Place a bid\n");
    printf("3. Exit\n");
}

void register_bidder(struct auction* auction) {
    printf("Register as a bidder\n");
    printf("Enter your name: ");
    scanf("%s", auction->bidders[auction->num_bidders].name);
    auction->num_bidders++;
}

void place_bid(struct auction* auction) {
    print_menu();
    int choice;
    scanf("%d", &choice);

    if (choice != 2) {
        return;
    }

    printf("Enter your bid: ");
    int bid;
    scanf("%d", &bid);

    if (bid < auction->min_bid) {
        printf("Your bid is lower than the minimum bid.\n");
        return;
    }

    for (int i = 0; i < auction->num_bidders; i++) {
        if (strcmp(auction->bidders[i].name, "") == 0) {
            strcpy(auction->bidders[i].name, "");
            auction->bidders[i].bid = bid;
            printf("Bid placed successfully.\n");
            auction->current_bid = bid;
            return;
        }

        if (auction->bidders[i].bid < bid) {
            int j;
            for (j = auction->num_bidders; j > i; j--) {
                auction->bidders[j] = auction->bidders[j - 1];
            }
            auction->bidders[i] = (struct bidder) { .bid = bid };
            strcpy(auction->bidders[i].name, "");
            printf("Bid placed successfully.\n");
            auction->current_bid = bid;
            return;
        }
    }

    struct bidder new_bidder = { .bid = bid };
    strcpy(new_bidder.name, "");
    auction->bidders[auction->num_bidders] = new_bidder;
    auction->num_bidders++;
}

void auction_close(struct auction* auction) {
    if (auction->num_bidders == 0) {
        printf("No bidders for this auction.\n");
        return;
    }

    printf("Auction closed.\n");
    printf("Winner: %s\n", auction->bidders[0].name);
    printf("Winning bid: %d\n", auction->current_bid);
}