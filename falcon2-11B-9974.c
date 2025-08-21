//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <limits.h>
#define MAX_BIDDERS 100
#define MAX_ITEMS 100
#define MAX_BIDS 100
typedef struct bidder {
    int id;
    char name[100];
    int current_bid;
    int bids_remaining;
} bidder;
typedef struct item {
    int id;
    char name[100];
    int starting_bid;
    int current_bid;
    int winner_id;
} item;
int bidder_count = 0;
int item_count = 0;
bidder bidder_array[MAX_BIDDERS];
item item_array[MAX_ITEMS];
int main() {
    // Initialize bidder and item arrays
    for (int i = 0; i < MAX_BIDDERS; i++) {
        memset(&bidder_array[i], 0, sizeof(bidder));
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        memset(&item_array[i], 0, sizeof(item));
    }
    // Create some items
    item_array[0].id = 1;
    strcpy(item_array[0].name, "Laptop");
    item_array[0].starting_bid = 500;
    item_array[0].current_bid = 700;
    item_array[0].winner_id = 0;
    item_array[1].id = 2;
    strcpy(item_array[1].name, "Smartphone");
    item_array[1].starting_bid = 300;
    item_array[1].current_bid = 400;
    item_array[1].winner_id = 0;
    item_array[2].id = 3;
    strcpy(item_array[2].name, "Headphones");
    item_array[2].starting_bid = 50;
    item_array[2].current_bid = 100;
    item_array[2].winner_id = 0;
    // Create some bidders
    bidder_array[0].id = 1;
    strcpy(bidder_array[0].name, "Alice");
    bidder_array[0].current_bid = 0;
    bidder_array[0].bids_remaining = 3;
    bidder_array[1].id = 2;
    strcpy(bidder_array[1].name, "Bob");
    bidder_array[1].current_bid = 0;
    bidder_array[1].bids_remaining = 3;
    bidder_array[2].id = 3;
    strcpy(bidder_array[2].name, "Charlie");
    bidder_array[2].current_bid = 0;
    bidder_array[2].bids_remaining = 3;
    // Start the auction
    int item_index = 0;
    int bidder_index = 0;
    int current_bid = item_array[item_index].starting_bid;
    while (item_index < item_count) {
        printf("Auction %d: %s\n", item_index+1, item_array[item_index].name);
        printf("Current bid: %d\n", current_bid);
        printf("Bidders: ");
        for (int i = 0; i < bidder_count; i++) {
            if (bidder_array[i].current_bid > 0) {
                printf("%s (%d)\n", bidder_array[i].name, bidder_array[i].current_bid);
            }
        }
        printf("Enter a bid (0 to end auction): ");
        char input[100];
        scanf("%s", input);
        if (strcmp(input, "0") == 0) {
            break;
        }
        else if (strcmp(input, "q") == 0) {
            printf("Exiting auction...\n");
            break;
        }
        else if (atoi(input) > current_bid) {
            current_bid = atoi(input);
            for (int i = 0; i < bidder_count; i++) {
                if (bidder_array[i].current_bid == current_bid) {
                    bidder_array[i].current_bid = 0;
                    bidder_array[i].bids_remaining -= 1;
                }
            }
            item_array[item_index].current_bid = current_bid;
            item_array[item_index].winner_id = bidder_array[0].id;
        }
        else {
            printf("Invalid bid. Please enter a number greater than or equal to the current bid.\n");
        }
        item_index += 1;
    }
    // Print the results
    for (int i = 0; i < item_count; i++) {
        printf("Auction %d: %s\n", i+1, item_array[i].name);
        printf("Current bid: %d\n", item_array[i].current_bid);
        printf("Winner: %s\n", bidder_array[item_array[i].winner_id].name);
    }
    return 0;
}