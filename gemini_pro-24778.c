//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_BIDS 100

typedef struct {
    int item_id;
    char *item_name;
    float current_bid;
    time_t end_time;
    int num_bids;
    pthread_mutex_t lock;
} item_t;

typedef struct {
    int bid_id;
    int item_id;
    float amount;
    time_t time;
} bid_t;

item_t items[MAX_ITEMS];
bid_t bids[MAX_BIDS];
pthread_mutex_t items_lock;
pthread_mutex_t bids_lock;

void init_auction() {
    pthread_mutex_init(&items_lock, NULL);
    pthread_mutex_init(&bids_lock, NULL);

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].item_id = i;
        items[i].item_name = malloc(100);
        sprintf(items[i].item_name, "Item %d", i);
        items[i].current_bid = 0.0;
        items[i].end_time = time(NULL) + 600;
        items[i].num_bids = 0;
        pthread_mutex_init(&items[i].lock, NULL);
    }
}

void place_bid(int item_id, float amount) {
    pthread_mutex_lock(&items_lock);
    item_t *item = &items[item_id];
    pthread_mutex_lock(&item->lock);

    if (time(NULL) > item->end_time) {
        printf("Sorry, the auction for item %s has ended.\n", item->item_name);
        pthread_mutex_unlock(&item->lock);
        pthread_mutex_unlock(&items_lock);
        return;
    }

    if (amount > item->current_bid) {
        pthread_mutex_lock(&bids_lock);
        bid_t *bid = &bids[item->num_bids++];
        bid->bid_id = item->num_bids;
        bid->item_id = item_id;
        bid->amount = amount;
        bid->time = time(NULL);
        pthread_mutex_unlock(&bids_lock);

        item->current_bid = amount;
        printf("Bid placed successfully for item %s. Current bid: $%.2f\n", item->item_name, item->current_bid);
    } else {
        printf("Sorry, your bid of $%.2f is too low. Current bid: $%.2f\n", amount, item->current_bid);
    }

    pthread_mutex_unlock(&item->lock);
    pthread_mutex_unlock(&items_lock);
}

void print_item(item_t *item) {
    printf("Item: %s\n", item->item_name);
    printf("Current bid: $%.2f\n", item->current_bid);
    printf("Time remaining: %ld seconds\n", item->end_time - time(NULL));
}

void print_all_items() {
    pthread_mutex_lock(&items_lock);
    for (int i = 0; i < MAX_ITEMS; i++) {
        pthread_mutex_lock(&items[i].lock);
        print_item(&items[i]);
        pthread_mutex_unlock(&items[i].lock);
    }
    pthread_mutex_unlock(&items_lock);
}

int main() {
    init_auction();

    while (1) {
        int choice;
        printf("\n1. Place bid\n2. Print all items\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int item_id;
                float amount;
                printf("Enter item ID: ");
                scanf("%d", &item_id);
                printf("Enter bid amount: ");
                scanf("%f", &amount);
                place_bid(item_id, amount);
                break;
            case 2:
                print_all_items();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}