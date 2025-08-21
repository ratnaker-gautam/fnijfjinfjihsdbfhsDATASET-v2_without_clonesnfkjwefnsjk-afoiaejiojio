//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ITEMS 100
#define MAX_USERS 100
#define MAX_BIDS 1000

typedef struct {
    int id;
    char name[50];
    double balance;
} user;

typedef struct {
    int id;
    char name[100];
    double price;
    int seller_id;
} item;

typedef struct {
    int id;
    int item_id;
    double amount;
    int buyer_id;
} bid;

user users[MAX_USERS];
item items[MAX_ITEMS];
bid bids[MAX_BIDS];

int num_users = 0;
int num_items = 0;
int num_bids = 0;

void create_user(char* name, double balance) {
    int id = num_users++;
    strcpy(users[id].name, name);
    users[id].balance = balance;
}

void create_item(char* name, double price, int seller_id) {
    int id = num_items++;
    strcpy(items[id].name, name);
    items[id].price = price;
    items[id].seller_id = seller_id;
}

void place_bid(int item_id, double amount, int buyer_id) {
    int id = num_bids++;
    bids[id].item_id = item_id;
    bids[id].amount = amount;
    bids[id].buyer_id = buyer_id;
}

void display_users() {
    printf("Users:\n");
    for(int i=0; i<num_users; i++) {
        printf("%d. %s - Balance: %.2f\n", i+1, users[i].name, users[i].balance);
    }
}

void display_items() {
    printf("\nItems:\n");
    for(int i=0; i<num_items; i++) {
        printf("%d. %s - Price: %.2f - Seller: %d\n", i+1, items[i].name, items[i].price, items[i].seller_id);
    }
}

void display_bids() {
    printf("\nBids:\n");
    for(int i=0; i<num_bids; i++) {
        printf("%d. Item: %d - Amount: %.2f - Buyer: %d\n", i+1, bids[i].item_id, bids[i].amount, bids[i].buyer_id);
    }
}

int main() {
    create_user("Alice", 1000.00);
    create_user("Bob", 2000.00);
    create_user("Charlie", 3000.00);

    create_item("Futuristic Car", 5000.00, 0);
    create_item("Hoverboard", 2000.00, 1);
    create_item("Jetpack", 10000.00, 2);

    place_bid(0, 4500.00, 0);
    place_bid(1, 2500.00, 1);
    place_bid(2, 9000.00, 2);

    display_users();
    display_items();
    display_bids();

    return 0;
}