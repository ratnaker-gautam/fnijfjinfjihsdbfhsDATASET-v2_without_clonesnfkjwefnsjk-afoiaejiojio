//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ITEM_NAME_LENGTH 50
#define ITEM_DESC_LENGTH 200
#define MAX_BIDS 100
#define MAX_USERS 10

typedef struct {
    char name[ITEM_NAME_LENGTH];
    char description[ITEM_DESC_LENGTH];
    float startingPrice;
    float currentBid;
    char highestBidder[ITEM_NAME_LENGTH];
    time_t endTime;
} Item;

typedef struct {
    char username[ITEM_NAME_LENGTH];
    int itemsWon;
} User;

void initializeItem(Item *item, const char *name, const char *description, float startingPrice, int duration) {
    strncpy(item->name, name, ITEM_NAME_LENGTH);
    strncpy(item->description, description, ITEM_DESC_LENGTH);
    item->startingPrice = startingPrice;
    item->currentBid = startingPrice;
    strncpy(item->highestBidder, "No one", ITEM_NAME_LENGTH);
    item->endTime = time(NULL) + duration;
}

void placeBid(Item *item, User *user, float bidAmount) {
    if (time(NULL) > item->endTime) {
        printf("Auction for '%s' has ended.\n", item->name);
        return;
    }
    if (bidAmount <= item->currentBid) {
        printf("Bid must be higher than the current bid of %.2f.\n", item->currentBid);
        return;
    }

    item->currentBid = bidAmount;
    strncpy(item->highestBidder, user->username, ITEM_NAME_LENGTH);
    printf("Bid of %.2f placed on item '%s' by %s.\n", bidAmount, item->name, user->username);
}

void printAuctionStatus(Item *item) {
    printf("Item: %s\n", item->name);
    printf("Description: %s\n", item->description);
    printf("Starting Price: %.2f\n", item->startingPrice);
    printf("Current Bid: %.2f\n", item->currentBid);
    printf("Highest Bidder: %s\n", item->highestBidder);
    printf("Auction Ends In: %ld seconds\n\n", item->endTime - time(NULL));
}

void endAuction(Item *item, User *userList, int userCount) {
    printf("Auction for '%s' has ended.\n", item->name);
    if (strcmp(item->highestBidder, "No one") != 0) {
        printf("Congratulations %s! You have won the item '%s' with a bid of %.2f.\n", 
                item->highestBidder, item->name, item->currentBid);
        for (int i = 0; i < userCount; i++) {
            if (strcmp(userList[i].username, item->highestBidder) == 0) {
                userList[i].itemsWon++;
            }
        }
    } else {
        printf("No bids were placed. The item '%s' remains unsold.\n", item->name);
    }
}

void printUsers(User *userList, int userCount) {
    printf("User Statistics:\n");
    for (int i = 0; i < userCount; i++) {
        printf("User: %s - Items Won: %d\n", userList[i].username, userList[i].itemsWon);
    }
}

int main() {
    Item auctionItem;
    User users[MAX_USERS] = {{"Wanderer"}, {"Scavenger"}, {"Drifter"}, {"Survivor"}, {"Nomad"}};
    int userCount = 5;

    initializeItem(&auctionItem, "Ancient Weapon", "A rusty sword enchanted with mysterious powers.", 10.0, 30);

    while (1) {
        printAuctionStatus(&auctionItem);
        
        char command[10];
        printf("Enter command (bid, end, stats, exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "bid") == 0) {
            char username[ITEM_NAME_LENGTH];
            float bidAmount;
            printf("Enter your username: ");
            scanf("%s", username);
            printf("Enter your bid amount: ");
            scanf("%f", &bidAmount);

            User currentUser = {"No User"};
            for (int i = 0; i < userCount; i++) {
                if (strcmp(users[i].username, username) == 0) {
                    currentUser = users[i];
                    break;
                }
            }
            placeBid(&auctionItem, &currentUser, bidAmount);
        } else if (strcmp(command, "end") == 0) {
            endAuction(&auctionItem, users, userCount);
            break;
        } else if (strcmp(command, "stats") == 0) {
            printUsers(users, userCount);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }

        // Check if auction has ended
        if (time(NULL) > auctionItem.endTime) {
            endAuction(&auctionItem, users, userCount);
            break;
        }
        
        sleep(1);
    }

    return 0;
}