//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int starting_bid;
    int current_bid;
    struct Item* next;
} Item;

void display_items(Item* head) {
    Item* current = head;
    while (current) {
        printf("%s - Starting Bid: %d, Current Bid: %d\n", current->name, current->starting_bid, current->current_bid);
        current = current->next;
    }
}

void place_bid(Item* head, int bidder_id, int bid) {
    Item* current = head;
    while (current) {
        if (strcmp(current->name, bidder_id) == 0) {
            if (bid > current->current_bid) {
                current->current_bid = bid;
            }
        }
        current = current->next;
    }
}

int main() {
    Item* head = NULL;
    head = create_item_list();

    display_items(head);

    place_bid(head, "John Doe", 50);
    place_bid(head, "Jane Doe", 60);

    display_items(head);

    return 0;
}

void create_item_list() {
    Item* head = malloc(sizeof(Item));
    head->name[0] = '\0';
    head->starting_bid = 0;
    head->current_bid = 0;
    head->next = NULL;

    return head;
}