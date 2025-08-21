//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100

typedef struct {
    int id;
    char name[50];
    int balance;
} Bidder;

typedef struct {
    int id;
    char name[100];
    int starting_price;
    int current_price;
    int bidder_id;
    int bidder_name[50];
} Item;

Bidder bidders[MAX_BIDDERS];
Item items[MAX_ITEMS];

int num_bidders = 0;
int num_items = 0;

void create_bidder(int id, char* name, int balance) {
    strcpy(bidders[id].name, name);
    bidders[id].id = id;
    bidders[id].balance = balance;
    num_bidders++;
}

void create_item(int id, char* name, int starting_price, int bidder_id, char* bidder_name) {
    strcpy(items[id].name, name);
    items[id].id = id;
    items[id].starting_price = starting_price;
    items[id].current_price = starting_price;
    items[id].bidder_id = bidder_id;
    strcpy(items[id].bidder_name, bidder_name);
    num_items++;
}

void display_bidders() {
    printf("Bidders:\n");
    for (int i = 0; i < num_bidders; i++) {
        printf("%d. %s - Balance: $%d\n", i+1, bidders[i].name, bidders[i].balance);
    }
}

void display_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - Starting Price: $%d - Current Price: $%d - Bidder: %s\n", i+1, items[i].name, items[i].starting_price, items[i].current_price, bidders[items[i].bidder_id].name);
    }
}

void bid_on_item(int item_id, int bid_amount) {
    if (items[item_id].current_price <= bid_amount) {
        items[item_id].current_price = bid_amount;
        items[item_id].bidder_id = -1; // Reset the bidder ID to -1 to indicate that the item is available for bidding
    }
}

int main() {
    create_bidder(1, "John", 1000);
    create_bidder(2, "Jane", 500);
    create_item(1, "iPhone X", 800, 1, "John");
    create_item(2, "MacBook Pro", 1500, 2, "Jane");

    display_bidders();
    display_items();

    bid_on_item(1, 900);
    display_items();

    return 0;
}