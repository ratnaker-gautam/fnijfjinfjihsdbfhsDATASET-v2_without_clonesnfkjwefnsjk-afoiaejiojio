//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    int starting_bid;
    int current_bid;
    time_t timestamp;
} Item;

Item items[MAX_ITEMS];

void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].starting_bid = 0;
        items[i].current_bid = 0;
        items[i].timestamp = 0;
    }
}

void add_item(char *name, int quantity, int starting_bid) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].starting_bid = starting_bid;
            items[i].current_bid = starting_bid;
            items[i].timestamp = time(NULL);
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void bid(char *name, int amount) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(name, items[i].name) == 0) {
            if (amount > items[i].current_bid) {
                items[i].current_bid = amount;
                printf("Bid accepted: %s - %d.\n", items[i].name, items[i].current_bid);
            } else {
                printf("Error: Bid lower than current bid.\n");
            }
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void list_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - Starting bid: %d - Current bid: %d - Timestamp: %ld\n", items[i].name, items[i].quantity, items[i].starting_bid, items[i].current_bid, items[i].timestamp);
        }
    }
}

int main() {
    initialize_items();

    add_item("Rusty Sword", 10, 50);
    add_item("Elven Bow", 5, 20);
    add_item("Dragonstone Ring", 2, 75);

    list_items();

    bid("John", 60);
    bid("Mary", 80);

    list_items();

    return 0;
}