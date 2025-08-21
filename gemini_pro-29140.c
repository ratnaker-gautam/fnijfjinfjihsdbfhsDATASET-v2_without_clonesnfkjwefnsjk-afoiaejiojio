//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A symphony of shimmering gems
typedef struct Gem {
    char name[50];
    int basePrice;
    int currentBid;
    int bidder;
} Gem;

// A starry constellation of bidders
typedef struct Bidder {
    char name[50];
    int goldCoins;
} Bidder;

// Unveiling the treasures
Gem gems[] = {
    {"Star of Orion", 1000, 0, 0},
    {"Moonstone of Serenity", 500, 0, 0},
    {"Emerald of Destiny", 1500, 0, 0},
    {"Amethyst of Fortune", 750, 0, 0},
    {"Diamond of Dreams", 2000, 0, 0}
};

// A gathering of eager bidders
Bidder bidders[] = {
    {"Elara", 5000},
    {"Orion", 3000},
    {"Cassiopeia", 4000},
    {"Perseus", 2500},
    {"Andromeda", 1800}
};

void announceGem(Gem gem) {
    printf("\nBehold, the enchanting %s!\n", gem.name);
    printf("Base Price: %d\n", gem.basePrice);
}

void displayBidders(Bidder bidders[], int numBidders) {
    printf("\nOur bidders, ready to enchant the night:\n");
    for (int i = 0; i < numBidders; i++) {
        printf("%s - Gold Coins: %d\n", bidders[i].name, bidders[i].goldCoins);
    }
}

void acceptBid(Gem* gem, Bidder* bidder, int bid) {
    if (bid > gem->currentBid) {
        gem->currentBid = bid;
        gem->bidder = bidder->name;
        printf("\n%s, may the stars align in your favor for bidding %d\n", bidder->name, bid);
    } else {
        printf("\nYour bid, fair %s, falls short of the current enchantment\n", bidder->name);
    }
}

void runAuction() {
    printf("\nAs the moon rises, the Enchanted Digital Auction commences...\n");
    int numGems = sizeof(gems) / sizeof(gems[0]);
    int numBidders = sizeof(bidders) / sizeof(bidders[0]);
    srand(time(0));
    
    for (int i = 0; i < numGems; i++) {
        announceGem(gems[i]);
        displayBidders(bidders, numBidders);
        for (int j = 0; j < numBidders; j++) {
            int bid = rand() % 500 + gems[i].basePrice;
            acceptBid(&gems[i], &bidders[j], bid);
        }
    }
}

void concludeAuction() {
    printf("\nAs the celestial tapestry fades, the auction draws to a close\n");
    for (int i = 0; i < sizeof(gems) / sizeof(gems[0]); i++) {
        printf("\nThe %s was won by %s for the enchanting price of %d\n", gems[i].name, gems[i].bidder, gems[i].currentBid);
    }
}

int main() {
    runAuction();
    concludeAuction();
    return 0;
}