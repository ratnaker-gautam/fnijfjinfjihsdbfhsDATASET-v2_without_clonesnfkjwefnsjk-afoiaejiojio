//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: automated
#include <stdio.h>
#include <stdlib.h>

int get_input() {
    char input[100];
    printf("Enter a bid: ");
    fgets(input, sizeof(input), stdin);
    return atoi(input);
}

void print_items(int items[], int num_items) {
    int i;
    for (i = 0; i < num_items; i++) {
        printf("%d ", items[i]);
    }
    printf("\n");
}

int get_bid(int items[], int num_items) {
    int bid, i;
    printf("Bidding on item ");
    for (i = 0; i < num_items; i++) {
        printf("%d", items[i]);
        if (i < num_items - 1) {
            printf(",");
        }
    }
    printf("\nEnter your bid: ");
    bid = get_input();
    return bid;
}

int check_highest_bid(int items[], int num_items, int bid) {
    int i, highest_bid = 0;
    for (i = 0; i < num_items; i++) {
        if (items[i] > highest_bid) {
            highest_bid = items[i];
        }
    }
    if (highest_bid == bid) {
        return 1;
    }
    return 0;
}

int main() {
    int items[3] = {5, 10, 15};
    int num_items = 3;
    int bid;
    do {
        bid = get_bid(items, num_items);
        if (check_highest_bid(items, num_items, bid)) {
            printf("You win! The item is yours.\n");
            break;
        }
    } while (1);
    return 0;
}