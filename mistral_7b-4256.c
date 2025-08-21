//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_USERS 100
#define MAX_ITEMS 10
#define MAX_NAME_LEN 20
#define MAX_BID_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    int bid;
} User;

typedef struct {
    char name[MAX_NAME_LEN];
    int highest_bid;
    User highest_bidder;
} Item;

Item items[MAX_ITEMS];
User users[MAX_USERS];
int num_users = 0;
int num_items = 0;

void register_user(char* name) {
    strcpy(users[num_users].name, name);
    num_users++;
}

void bid_on_item(int item_index, char* name, int bid) {
    if (num_items <= item_index || num_users <= num_items || strchr(users[num_users-1].name, ' ') || strlen(name) >= MAX_NAME_LEN || strlen(name) <= 0 || strlen(name) >= MAX_NAME_LEN || strlen(name) > 0 && strlen(name) < MAX_NAME_LEN) {
        printf("Invalid registration or bid.\n");
        return;
    }

    strcpy(items[item_index].name, name);
    items[item_index].highest_bid = items[item_index].highest_bid < bid ? bid : items[item_index].highest_bid;
    items[item_index].highest_bidder = items[item_index].highest_bidder.bid != items[item_index].highest_bid ? items[item_index].highest_bidder : users[num_users-1];
    users[num_users-1].bid = bid;
    num_users++;
}

int main() {
    int i, j;

    // Initialize items
    for (i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "Item ");
        items[i].highest_bid = 0;
    }

    // Register users
    register_user("Alice");
    register_user("Bob");
    register_user("Charlie");

    // Users bid on items
    bid_on_item(0, "Alice", 5);
    bid_on_item(0, "Bob", 7);
    bid_on_item(0, "Alice", 8);
    bid_on_item(1, "Charlie", 3);

    // Display highest bids and their bidder
    for (i = 0; i < num_items; i++) {
        printf("Highest bid for %s is %d by %s\n", items[i].name, items[i].highest_bid, items[i].highest_bidder.name);
    }

    return 0;
}