//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEM 100
#define MAX_USER 100
#define MAX_BID 100

typedef struct {
    char name[50];
    int id;
    int bid;
} User;

typedef struct {
    char name[50];
    int id;
    int price;
    int bid;
    User* bidder;
} Item;

void init_user(User* user) {
    strcpy(user->name, "Anonymous");
    user->id = rand() % MAX_USER;
    user->bid = 0;
}

void init_item(Item* item) {
    strcpy(item->name, "Item");
    item->id = rand() % MAX_ITEM;
    item->price = rand() % 100;
    item->bid = 0;
    item->bidder = NULL;
}

void print_user(User* user) {
    printf("User %d: %s\n", user->id, user->name);
}

void print_item(Item* item) {
    printf("Item %d: %s\n", item->id, item->name);
    printf("Price: $%d\n", item->price);
    printf("Bid: $%d\n", item->bid);
    if (item->bidder!= NULL) {
        printf("Bidder: User %d\n", item->bidder->id);
    }
}

int main() {
    srand(time(NULL));

    // Initialize users
    User users[MAX_USER];
    for (int i = 0; i < MAX_USER; i++) {
        init_user(&users[i]);
    }

    // Initialize items
    Item items[MAX_ITEM];
    for (int i = 0; i < MAX_ITEM; i++) {
        init_item(&items[i]);
    }

    // Start auction
    int round = 0;
    while (1) {
        printf("\nRound %d:\n", round);
        for (int i = 0; i < MAX_ITEM; i++) {
            print_item(&items[i]);
        }
        for (int i = 0; i < MAX_USER; i++) {
            print_user(&users[i]);
        }

        int done = 1;
        for (int i = 0; i < MAX_ITEM; i++) {
            if (items[i].bid == 0) {
                done = 0;
                break;
            }
        }
        if (done) {
            break;
        }

        round++;
    }

    return 0;
}