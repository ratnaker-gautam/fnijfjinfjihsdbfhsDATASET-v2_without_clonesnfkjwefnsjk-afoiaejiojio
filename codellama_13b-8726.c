//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDS 10
#define MAX_NAME_LEN 32

struct bid {
    char name[MAX_NAME_LEN];
    int amount;
};

struct auction {
    char item_name[MAX_NAME_LEN];
    int starting_price;
    int current_price;
    struct bid bids[MAX_BIDS];
    int num_bids;
};

int main() {
    struct auction auction = {
        .item_name = "Macbook Pro",
        .starting_price = 1000,
        .current_price = 1000,
        .num_bids = 0
    };

    int i;
    for (i = 0; i < MAX_BIDS; i++) {
        auction.bids[i].name[0] = '\0';
        auction.bids[i].amount = 0;
    }

    while (1) {
        printf("Enter bidder name: ");
        fgets(auction.bids[auction.num_bids].name, MAX_NAME_LEN, stdin);
        auction.bids[auction.num_bids].name[strlen(auction.bids[auction.num_bids].name) - 1] = '\0';
        printf("Enter bid amount: ");
        scanf("%d", &auction.bids[auction.num_bids].amount);
        if (auction.bids[auction.num_bids].amount > auction.current_price) {
            auction.current_price = auction.bids[auction.num_bids].amount;
        }
        auction.num_bids++;
        printf("Current price: %d\n", auction.current_price);
        printf("Bidder name: %s\n", auction.bids[auction.num_bids - 1].name);
        printf("Bid amount: %d\n", auction.bids[auction.num_bids - 1].amount);
    }

    return 0;
}