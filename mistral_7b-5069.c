//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 50
#define MAX_BID 10000
#define MIN_INCREMENT 10

typedef struct {
    int id;
    char name[50];
    int current_bid;
    int highest_bid;
    int time_left;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void initialize_item(Item *item, int id, char *name, int starting_bid) {
    item->id = id;
    strcpy(item->name, name);
    item->current_bid = starting_bid;
    item->highest_bid = starting_bid;
    item->time_left = 60 * 60; // 1 hour
}

void print_item(Item item) {
    printf("Item %d: %s. Current bid: %d. Time left: %d.\n", item.id, item.name, item.current_bid, item.time_left);
}

void auction_item(int item_id) {
    Item *item = &items[item_id];

    if (item->time_left <= 0) {
        printf("Item %d: Auction finished.\n", item->id);
        return;
    }

    int new_bid = item->current_bid + MIN_INCREMENT;

    for (int i = 0; i < num_items; i++) {
        if (items[i].time_left > 0 && items[i].id != item_id && items[i].current_bid >= new_bid) {
            new_bid = items[i].current_bid + MIN_INCREMENT;
        }
    }

    item->current_bid = new_bid;

    if (item->current_bid > item->highest_bid) {
        item->highest_bid = item->current_bid;
    }

    item->time_left -= 1;
}

int main() {
    srand(time(NULL));

    initialize_item(&items[0], 1, "iPhone 12 Pro", 500);
    initialize_item(&items[1], 2, "Samsung Galaxy S21 Ultra", 600);
    initialize_item(&items[2], 3, "Apple Watch Series 6", 300);

    num_items = 3;

    while (1) {
        printf("\n----------------------------------------\n");
        for (int i = 0; i < num_items; i++) {
            print_item(items[i]);
        }
        printf("\n----------------------------------------\n");

        int choice;
        scanf("%d", &choice);

        if (choice < 1 || choice > num_items) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        auction_item(choice - 1);

        if (items[choice - 1].time_left <= 0) {
            printf("Item %d sold for %d.\n", items[choice - 1].id, items[choice - 1].highest_bid);
            num_items--;

            for (int i = choice; i < num_items; i++) {
                items[i].id--;
            }
        }

        int exit;
        scanf("%d", &exit);

        if (exit == 1) {
            break;
        }
    }

    return 0;
}