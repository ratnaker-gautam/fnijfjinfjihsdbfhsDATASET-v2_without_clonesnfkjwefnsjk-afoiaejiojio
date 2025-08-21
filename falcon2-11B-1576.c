//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10
#define MAX_AMOUNT_LEN 10

typedef struct item {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
    char amount[MAX_AMOUNT_LEN];
} item_t;

typedef struct tracker {
    item_t items[MAX_ITEMS];
    int num_items;
} tracker_t;

void print_item(item_t *item) {
    printf("%s: $%.2f * %s\n", item->name, atof(item->price), item->amount);
}

void print_tracker(tracker_t *tracker) {
    printf("Expense Tracker\n");
    printf("----------------\n");
    for (int i = 0; i < tracker->num_items; i++) {
        print_item(tracker->items + i);
    }
}

void add_item(tracker_t *tracker, char *name, char *price, char *amount) {
    char *pname = strdup(name);
    char *pprice = strdup(price);
    char *pamount = strdup(amount);

    item_t new_item;
    strncpy(new_item.name, pname, MAX_NAME_LEN);
    strncpy(new_item.price, pprice, MAX_PRICE_LEN);
    strncpy(new_item.amount, pamount, MAX_AMOUNT_LEN);

    if (tracker->num_items >= MAX_ITEMS) {
        fprintf(stderr, "Too many items!\n");
        return;
    }

    tracker->items[tracker->num_items] = new_item;
    tracker->num_items++;
}

int main() {
    tracker_t tracker;
    tracker.num_items = 0;

    add_item(&tracker, "Cyberware implant", "1000", "1");
    add_item(&tracker, "Pistol upgrade", "200", "5");
    add_item(&tracker, "Body armor", "500", "1");
    add_item(&tracker, "Food", "10", "3");
    add_item(&tracker, "Medkit", "50", "1");
    add_item(&tracker, "Molecular disintegrator", "10000", "1");
    add_item(&tracker, "Grenade launcher", "500", "3");
    add_item(&tracker, "Body enhancer", "2000", "1");
    add_item(&tracker, "Clothing", "50", "3");

    print_tracker(&tracker);

    return 0;
}