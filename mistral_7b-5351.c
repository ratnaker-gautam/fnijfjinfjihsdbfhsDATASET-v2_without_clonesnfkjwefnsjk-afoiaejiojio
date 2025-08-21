//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BIDDERS 50
#define MAX_BIDS 10

typedef struct {
    int id;
    char name[50];
    float balance;
} bidder_struct;

bidder_struct bidders[MAX_BIDDERS];
int num_bidders = 0;

void register_bidder(char *name, float balance) {
    if (num_bidders >= MAX_BIDDERS) {
        printf("Max number of bidders reached.\n");
        return;
    }

    strcpy(bidders[num_bidders].name, name);
    bidders[num_bidders].balance = balance;
    bidders[num_bidders].id = num_bidders + 1;
    num_bidders++;
}

float auction(float starting_price, int max_bids) {
    int num_bids = 0;
    float current_price = starting_price;

    for (int i = 0; i < num_bidders && num_bids < max_bids; i++) {
        if (bidders[i].balance >= current_price) {
            float bid = bidders[i].balance - current_price;
            bidders[i].balance -= bid;
            current_price += bid;
            num_bids++;
        } else {
            printf("Bidder %d does not have sufficient balance.\n", i + 1);
            break;
        }
    }

    return current_price;
}

int main() {
    float starting_price = 0.0;
    int max_bids = 10;

    register_bidder("Bidder 1", 100.0);
    register_bidder("Bidder 2", 120.0);
    register_bidder("Bidder 3", 80.0);
    register_bidder("Bidder 4", 90.0);
    register_bidder("Bidder 5", 110.0);

    printf("Starting price: %.2f\n", starting_price);
    printf("Maximum number of bids: %d\n", max_bids);

    float final_price = auction(starting_price, max_bids);
    printf("Item sold for: %.2f\n", final_price);

    return 0;
}