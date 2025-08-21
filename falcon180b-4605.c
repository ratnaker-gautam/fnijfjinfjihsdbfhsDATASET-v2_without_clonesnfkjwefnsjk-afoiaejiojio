//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MAX_BIDS 1000

typedef struct {
    char name[50];
    int id;
    int balance;
} Bidder;

typedef struct {
    char name[50];
    int id;
    int price;
    int bidder_id;
} Item;

typedef struct {
    int item_id;
    int bidder_id;
    int price;
} Bid;

Bidder bidders[MAX_BIDDERS];
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];

int num_bidders = 0;
int num_items = 0;
int num_bids = 0;

void create_bidder(char* name, int id) {
    strcpy(bidders[num_bidders].name, name);
    bidders[num_bidders].id = id;
    bidders[num_bidders].balance = 0;
    num_bidders++;
}

void create_item(char* name, int id, int price) {
    strcpy(items[num_items].name, name);
    items[num_items].id = id;
    items[num_items].price = price;
    num_items++;
}

void place_bid(int item_id, int bidder_id, int price) {
    int i;
    for (i = 0; i < num_bids; i++) {
        if (bids[i].item_id == item_id && bids[i].bidder_id == bidder_id) {
            bids[i].price = price;
            return;
        }
    }
    if (num_bids >= MAX_BIDS) {
        printf("Maximum number of bids reached.\n");
        return;
    }
    bids[num_bids].item_id = item_id;
    bids[num_bids].bidder_id = bidder_id;
    bids[num_bids].price = price;
    num_bids++;
}

void display_items() {
    int i;
    printf("Item ID | Item Name | Price | Current Bidder ID | Current Bid\n");
    for (i = 0; i < num_items; i++) {
        printf("%d | %s | $%d | %d | $%d\n", items[i].id, items[i].name, items[i].price, items[i].bidder_id, bids[items[i].bidder_id].price);
    }
}

void display_bidders() {
    int i;
    printf("Bidder ID | Bidder Name | Balance\n");
    for (i = 0; i < num_bidders; i++) {
        printf("%d | %s | $%d\n", bidders[i].id, bidders[i].name, bidders[i].balance);
    }
}

void main() {
    create_bidder("John Doe", 1);
    create_bidder("Jane Doe", 2);
    create_item("iPhone X", 1, 1000);
    create_item("MacBook Pro", 2, 2000);
    place_bid(1, 1, 1100);
    place_bid(2, 2, 2100);
    display_items();
    display_bidders();
}