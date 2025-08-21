//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_USERS 10
#define ITEM_NAME_LENGTH 50
#define MAX_BID_VALUE 10000

pthread_mutex_t lock;
int highestBid = 0;
char highestBidder[ITEM_NAME_LENGTH];
char auctionItem[ITEM_NAME_LENGTH];

typedef struct {
    char username[ITEM_NAME_LENGTH];
    int bid;
} User;

User users[MAX_USERS];
int userCount = 0;

void* placeBid(void* arg) {
    User* user = (User*)arg;

    pthread_mutex_lock(&lock);
    if (user->bid > highestBid) {
        highestBid = user->bid;
        strcpy(highestBidder, user->username);
        printf("%s's bid of %d is accepted!\n", user->username, user->bid);
        printf("Current highest bid: %d by %s\n", highestBid, highestBidder);
    } else {
        printf("%s's bid of %d is too low. Current highest bid is %d by %s\n", 
               user->username, user->bid, highestBid, highestBidder);
    }
    pthread_mutex_unlock(&lock);

    return NULL;
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached. Cannot register more users.\n");
        return;
    }

    User newUser;
    printf("Enter your username: ");
    scanf("%s", newUser.username);
    printf("Welcome %s! You can start bidding.\n", newUser.username);

    int bid;
    printf("Enter your bid: ");
    scanf("%d", &bid);
    newUser.bid = bid;

    pthread_t thread;
    pthread_create(&thread, NULL, placeBid, (void*)&newUser);
    pthread_detach(thread);
}

void displayAuctionInfo() {
    printf("\nAuction Item: %s\n", auctionItem);
    printf("Current highest bid: %d by %s\n\n", highestBid, highestBidder);
}

int main() {
    pthread_mutex_init(&lock, NULL);
    strcpy(auctionItem, "Vintage Painting");

    printf("Welcome to the Digital Auction System!\n");
    printf("Auctioning item: %s\n", auctionItem);
    
    char command[10];
    while (1) {
        printf("Type 'register' to register a user, 'info' to display current auction info, or 'exit' to exit: ");
        scanf("%s", command);
        
        if (strcmp(command, "register") == 0) {
            registerUser();
        } else if (strcmp(command, "info") == 0) {
            displayAuctionInfo();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    pthread_mutex_destroy(&lock);
    printf("Exiting the Digital Auction System. Goodbye!\n");
    return 0;
}