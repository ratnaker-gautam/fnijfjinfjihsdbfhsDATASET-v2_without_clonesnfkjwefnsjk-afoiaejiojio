//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100

struct item {
    char name[50];
    int min_bid;
    int curr_bid;
    int bidder;
};

struct bidder {
    char name[50];
    int id;
};

int num_items, num_bidders;
struct item items[MAX_ITEMS];
struct bidder bidders[MAX_BIDDERS];

void initialize() {
    num_items = 0;
    num_bidders = 0;
}

void add_item(char* name, int min_bid) {
    strcpy(items[num_items].name, name);
    items[num_items].min_bid = min_bid;
    items[num_items].curr_bid = 0;
    items[num_items].bidder = -1;
    num_items++;
}

void add_bidder(char* name) {
    strcpy(bidders[num_bidders].name, name);
    bidders[num_bidders].id = num_bidders;
    num_bidders++;
}

int get_bidder_id(char* name) {
    for (int i = 0; i < num_bidders; i++) {
        if (strcmp(bidders[i].name, name) == 0) {
            return bidders[i].id;
        }
    }
    return -1;
}

void place_bid(int item_id, int bid) {
    if (item_id >= 0 && item_id < num_items) {
        if (items[item_id].curr_bid < bid) {
            items[item_id].curr_bid = bid;
            items[item_id].bidder = get_bidder_id(bidders[0].name);
        }
    }
}

void display_items() {
    printf("Item\tMinimum Bid\tCurrent Bid\tBidder\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d\t\t%d\t\t%d\t\t%s\n", i+1, items[i].min_bid, items[i].curr_bid, items[i].bidder >= 0? bidders[items[i].bidder].name : "No one");
    }
}

void main() {
    initialize();
    add_item("Laptop", 1000);
    add_item("Phone", 500);
    add_bidder("John");
    add_bidder("Jane");
    add_bidder("Jack");
    place_bid(0, 1200);
    place_bid(1, 600);
    display_items();
}