//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_USERS 10
#define MAX_ITEMS 10
#define ITEM_NAME_LEN 50
#define USERNAME_LEN 20

typedef struct {
    char name[ITEM_NAME_LEN];
    float startingBid;
    float currentBid;
    int highestBidder;
    time_t endTime;
} Item;

typedef struct {
    char username[USERNAME_LEN];
    float walletBalance;
} User;

User users[MAX_USERS];
Item items[MAX_ITEMS];
int userCount = 0, itemCount = 0;

void addUser(char *username, float balance) {
    if (userCount < MAX_USERS) {
        strncpy(users[userCount].username, username, USERNAME_LEN);
        users[userCount].walletBalance = balance;
        userCount++;
        printf("User %s added with balance %.2f\n", username, balance);
    } else {
        printf("User limit reached!\n");
    }
}

void addItem(char *name, float startingBid) {
    if (itemCount < MAX_ITEMS) {
        strncpy(items[itemCount].name, name, ITEM_NAME_LEN);
        items[itemCount].startingBid = startingBid;
        items[itemCount].currentBid = startingBid;
        items[itemCount].highestBidder = -1;
        items[itemCount].endTime = time(NULL) + 30; // 30 seconds auction time
        itemCount++;
        printf("Item '%s' added with starting bid of %.2f\n", name, startingBid);
    } else {
        printf("Item limit reached!\n");
    }
}

void placeBid(int userIndex, int itemIndex, float bidAmount) {
    if (itemIndex >= itemCount || userIndex >= userCount) {
        printf("Invalid user or item index.\n");
        return;
    }

    Item *item = &items[itemIndex];
    User *user = &users[userIndex];

    if (bidAmount > item->currentBid && bidAmount <= user->walletBalance && time(NULL) < item->endTime) {
        item->currentBid = bidAmount;
        item->highestBidder = userIndex;
        user->walletBalance -= bidAmount;
        printf("User %s placed a bid of %.2f on item '%s'. Current highest bid is now %.2f.\n",
               user->username, bidAmount, item->name, item->currentBid);
    } else {
        printf("Bid invalid. Ensure it is above the current bid and within your balance.\n");
    }
}

void endAuction(int itemIndex) {
    if (itemIndex >= itemCount) {
        printf("Invalid item index.\n");
        return;
    }

    Item *item = &items[itemIndex];
    if (time(NULL) >= item->endTime) {
        printf("Item '%s' auction ended. ", item->name);
        if (item->highestBidder != -1) {
            printf("Winner: %s, Bid: %.2f\n", users[item->highestBidder].username, item->currentBid);
        } else {
            printf("No bids placed.\n");
        }
        item->highestBidder = -1; // reset for next auction
    } else {
        printf("Auction for '%s' still ongoing.\n", item->name);
    }
}

void displayResults() {
    for (int i = 0; i < itemCount; i++) {
        printf("Item: %s, Starting Bid: %.2f, Current Bid: %.2f, Highest Bidder: %s\n",
               items[i].name, items[i].startingBid, items[i].currentBid,
               (items[i].highestBidder == -1 ? "None" : users[items[i].highestBidder].username));
    }
}

int main() {
    addUser("Alice", 1000.0);
    addUser("Bob", 1500.0);
    addUser("Charlie", 800.0);

    addItem("Antique Vase", 100.0);
    addItem("Painting", 200.0);
    addItem("Sculpture", 300.0);

    placeBid(0, 0, 120.0); // Alice bids on Antique Vase
    placeBid(1, 0, 150.0); // Bob outbids Alice
    placeBid(2, 0, 130.0); // Charlie attempts to bid below current
    placeBid(0, 0, 160.0); // Alice outbids Bob

    placeBid(1, 1, 250.0); // Bob bids on Painting
    placeBid(2, 1, 300.0); // Charlie bids on Painting

    sleep(30); // Simulate wait for auction to end

    endAuction(0);
    endAuction(1);

    displayResults();

    return 0;
}