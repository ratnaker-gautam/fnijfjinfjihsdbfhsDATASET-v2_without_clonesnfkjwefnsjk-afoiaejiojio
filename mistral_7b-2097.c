//MISTRAL-7B DATASET v1.0 Category: Digital Auction System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define BID_INCREMENT 1.0

typedef struct {
 int id;
 char name[50];
 float bid;
} Bidder;

typedef struct {
 int id;
 char description[100];
 float starting_price;
 float current_price;
 float increment;
 int num_bidders;
 Bidder bidders[MAX_BIDDERS];
} Item;

void initialize_item(Item *item, int id, const char *description, float starting_price) {
 item->id = id;
 strcpy(item->description, description);
 item->starting_price = starting_price;
 item->current_price = starting_price;
 item->increment = BID_INCREMENT;
 item->num_bidders = 0;
}

void add_bidder(Item *item, Bidder bidder) {
 for (int i = 0; i < item->num_bidders; i++) {
 if (strcmp(item->bidders[i].name, bidder.name) == 0) {
 fprintf(stderr, "Bidder %s already exists.\n", bidder.name);
 return;
 }
 }
 item->bidders[item->num_bidders++] = bidder;
}

void place_bid(Item *item, const char *bidder_name, float bid) {
 for (int i = 0; i < item->num_bidders; i++) {
 if (strcmp(item->bidders[i].name, bidder_name) == 0) {
 item->bidders[i].bid = bid;
 if (bid > item->current_price) {
 item->current_price = bid;
 }
 return;
 }
 }
 fprintf(stderr, "Bidder %s not found.\n", bidder_name);
}

void print_item(const Item *item) {
 printf("Item %d:\n", item->id);
 printf("%s\n", item->description);
 printf("Current Price: %.2f\n", item->current_price);
 printf("Number of Bidders: %d\n", item->num_bidders);
 printf("\n");
}

int main() {
 srand(time(NULL));

 Item items[MAX_ITEMS];

 initialize_item(&items[0], 1, "An apple", 1.0);
 initialize_item(&items[1], 2, "A banana", 2.0);
 initialize_item(&items[2], 3, "A car", 10000.0);

 Bidder bidders[MAX_BIDDERS];

 strcpy(bidders[0].name, "Alice");
 bidders[0].bid = 1.5;
 add_bidder(&items[0], bidders[0]);

 strcpy(bidders[1].name, "Bob");
 bidders[1].bid = 1.8;
 add_bidder(&items[0], bidders[1]);

 strcpy(bidders[2].name, "Alice");
 place_bid(&items[0], "Alice", 2.0);

 strcpy(bidders[3].name, "Charlie");
 place_bid(&items[0], "Charlie", 2.5);

 strcpy(bidders[4].name, "Alice");
 place_bid(&items[0], "Alice", 3.0);

 print_item(&items[0]);

 return 0;
}