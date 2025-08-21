//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10
#define ITEM_NAME_LEN 50
#define USERNAME_LEN 30

typedef struct {
    char name[ITEM_NAME_LEN];
    int starting_price;
    int current_price;
    char highest_bidder[USERNAME_LEN];
    int bids[MAX_BIDS];
    int bid_count;
    time_t auction_end_time;
} Item;

typedef struct {
    char username[USERNAME_LEN];
    int balance;
} User;

Item items[MAX_ITEMS];
User users[MAX_ITEMS];
int item_count = 0;
int user_count = 0;

void initialize_user(User *user, const char *username, int balance) {
    strcpy(user->username, username);
    user->balance = balance;
}

void initialize_item(Item *item, const char *name, int starting_price, int duration) {
    strcpy(item->name, name);
    item->starting_price = starting_price;
    item->current_price = starting_price;
    strcpy(item->highest_bidder, "None");
    item->bid_count = 0;
    item->auction_end_time = time(NULL) + duration;
}

void display_items() {
    printf("\nAvailable Items for Bidding:\n");
    for (int i = 0; i < item_count; i++) {
        printf("Item %d: %s | Starting Price: %d | Current Price: %d | Highest Bidder: %s\n",
            i + 1, items[i].name, items[i].starting_price, items[i].current_price, items[i].highest_bidder);
    }
}

void place_bid(int item_index, const char *username, int bid_amount) {
    if (item_index < 0 || item_index >= item_count) {
        printf("Invalid item index.\n");
        return;
    }

    Item *item = &items[item_index];

    if (time(NULL) > item->auction_end_time) {
        printf("Auction for item %s has ended.\n", item->name);
        return;
    }

    if (bid_amount <= item->current_price) {
        printf("Bid must be higher than the current price %d.\n", item->current_price);
        return;
    }

    int user_index = -1;
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            user_index = i;
            break;
        }
    }

    if (user_index == -1) {
        printf("User %s does not exist.\n", username);
        return;
    }

    if (users[user_index].balance < bid_amount) {
        printf("Insufficient balance for user %s.\n", username);
        return;
    }

    users[user_index].balance -= bid_amount;
    item->current_price = bid_amount;
    strcpy(item->highest_bidder, username);
    item->bids[item->bid_count++] = bid_amount;

    printf("Bid of %d placed successfully by %s on item %s.\n", bid_amount, username, item->name);
}

void show_user_balance(const char *username) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("User %s has a balance of %d.\n", username, users[i].balance);
            return;
        }
    }
    printf("User %s does not exist.\n", username);
}

void auction_summary() {
    printf("\nAuction Summary:\n");
    for (int i = 0; i < item_count; i++) {
        if (time(NULL) > items[i].auction_end_time) {
            printf("Item %s is sold. Final Price: %d | Sold to: %s\n",
                items[i].name, items[i].current_price, items[i].highest_bidder);
        } else {
            printf("Item %s is still open for bidding.\n", items[i].name);
        }
    }
}

int main() {
    // Initialize Users
    initialize_user(&users[user_count++], "Alice", 500);
    initialize_user(&users[user_count++], "Bob", 300);
    
    // Initialize Items
    initialize_item(&items[item_count++], "Vintage Clock", 100, 30); // 30 seconds
    initialize_item(&items[item_count++], "Artistic Vase", 200, 45);  // 45 seconds
    
    while (1) {
        display_items();

        char command[100];
        printf("\nEnter command (bid/show_balance/summary/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "summary") == 0) {
            auction_summary();
        } else {
            char username[USERNAME_LEN];
            int item_index, bid_amount;

            if (sscanf(command, "bid %s %d %d", username, &item_index, &bid_amount) == 3) {
                place_bid(item_index - 1, username, bid_amount);
            } else if (sscanf(command, "show_balance %s", username) == 1) {
                show_user_balance(username);
            } else {
                printf("Invalid command format.\n");
            }
        }
    }

    return 0;
}