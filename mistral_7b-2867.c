//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <ctype.h>

#define MAX_BIDDER 10
#define MAX_BID 100
#define MIN_BID 1
#define AUCTION_NAME "The Cryptic Treasure"
#define BID_INCREMENT 5

typedef struct {
    char name[32];
    int bid;
} Bidder;

void _sleep(int ms) {
    usleep(ms * 1000);
}

void _random_string(char *str, int len) {
    int i;
    char chars[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!@#$%^&*()_+-=[]{}|;:,.<>?";

    for (i = 0; i < len; i++) {
        str[i] = chars[rand() % 62];
    }
    str[len] = '\0';
}

void _generate_bidder_name(char *name) {
    _random_string(name, rand() % 16 + 4);
}

Bidder bidders[MAX_BIDDER];
int num_bidders = 0;
int highest_bid = 0;
int round = 0;

void _auctioneer() {
    int i;
    char name[32];

    while (num_bidders < MAX_BIDDER) {
        round++;
        printf("\nRound %d:\n", round);

        _generate_bidder_name(name);
        printf("New bidder %s is joining the auction...\n", name);

        bidders[num_bidders].bid = rand() % (MAX_BID - MIN_BID + 1) + MIN_BID;
        printf("%s bids %d for %s.\n", name, bidders[num_bidders].bid, AUCTION_NAME);

        if (bidders[num_bidders].bid > highest_bid) {
            highest_bid = bidders[num_bidders].bid;
            printf("New highest bid is %d by %s.\n", highest_bid, name);
        }

        num_bidders++;
        _sleep(rand() % 500 + 500);
    }

    printf("The auction is closed. The winner is %s with a bid of %d.\n", bidders[num_bidders - 1].name, highest_bid);
}

int main() {
    srand(time(NULL));
    _auctioneer();

    for (int i = 0; i < num_bidders; i++) {
        free(bidders[i].name);
    }

    return 0;
}