//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: immersive
// Digital Auction System Example Program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent an item
typedef struct {
  char* name;
  float price;
  int bid;
} Item;

// Struct to represent a bidder
typedef struct {
  char* name;
  float balance;
} Bidder;

// Function to read in a list of items
void readItems(Item items[], int* numItems) {
  int i;
  for (i = 0; i < *numItems; i++) {
    scanf("%s %f", items[i].name, &items[i].price);
  }
}

// Function to read in a list of bidders
void readBidders(Bidder bidders[], int* numBidders) {
  int i;
  for (i = 0; i < *numBidders; i++) {
    scanf("%s %f", bidders[i].name, &bidders[i].balance);
  }
}

// Function to place bids
void placeBids(Item items[], int numItems, Bidder bidders[], int numBidders) {
  int i, j;
  for (i = 0; i < numItems; i++) {
    for (j = 0; j < numBidders; j++) {
      scanf("%f", &items[i].bid);
      if (items[i].bid > items[i].price) {
        items[i].price = items[i].bid;
        bidders[j].balance -= items[i].bid;
      }
    }
  }
}

// Function to print the final results
void printResults(Item items[], int numItems, Bidder bidders[], int numBidders) {
  int i, j;
  for (i = 0; i < numItems; i++) {
    printf("Item: %s\n", items[i].name);
    printf("Price: %f\n", items[i].price);
    for (j = 0; j < numBidders; j++) {
      if (bidders[j].balance > 0) {
        printf("Bidder: %s\n", bidders[j].name);
        printf("Balance: %f\n", bidders[j].balance);
      }
    }
  }
}

int main() {
  int numItems, numBidders;
  scanf("%d", &numItems);
  Item items[numItems];
  scanf("%d", &numBidders);
  Bidder bidders[numBidders];
  readItems(items, &numItems);
  readBidders(bidders, &numBidders);
  placeBids(items, numItems, bidders, numBidders);
  printResults(items, numItems, bidders, numBidders);
  return 0;
}