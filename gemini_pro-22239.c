//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100

typedef struct {
  int id;
  char *name;
  char *description;
  int starting_price;
  int current_price;
  int number_of_bids;
  int *bids;
} Item;

typedef struct {
  int id;
  char *name;
  int amount;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];

int number_of_items = 0;
int number_of_bids = 0;

void add_item(char *name, char *description, int starting_price) {
  items[number_of_items].id = number_of_items + 1;
  items[number_of_items].name = strdup(name);
  items[number_of_items].description = strdup(description);
  items[number_of_items].starting_price = starting_price;
  items[number_of_items].current_price = starting_price;
  items[number_of_items].number_of_bids = 0;
  items[number_of_items].bids = NULL;
  number_of_items++;
}

void add_bid(int item_id, char *name, int amount) {
  bids[number_of_bids].id = number_of_bids + 1;
  bids[number_of_bids].name = strdup(name);
  bids[number_of_bids].amount = amount;
  number_of_bids++;
  
  int i;
  for (i = 0; i < number_of_items; i++) {
    if (items[i].id == item_id) {
      items[i].current_price = amount;
      items[i].number_of_bids++;
      items[i].bids = realloc(items[i].bids, sizeof(int) * items[i].number_of_bids);
      items[i].bids[items[i].number_of_bids - 1] = number_of_bids;
      break;
    }
  }
}

void print_items() {
  int i;
  for (i = 0; i < number_of_items; i++) {
    printf("Item %d: %s\n", items[i].id, items[i].name);
    printf("  Description: %s\n", items[i].description);
    printf("  Starting price: %d\n", items[i].starting_price);
    printf("  Current price: %d\n", items[i].current_price);
    printf("  Number of bids: %d\n", items[i].number_of_bids);
    int j;
    for (j = 0; j < items[i].number_of_bids; j++) {
      printf("    Bid %d: %s (%d)\n", j + 1, bids[items[i].bids[j] - 1].name, bids[items[i].bids[j] - 1].amount);
    }
    printf("\n");
  }
}

int main() {
  add_item("Mona Lisa", "The most famous painting in the world", 1000000);
  add_item("Starry Night", "A masterpiece of modern art", 500000);
  add_item("The Scream", "A haunting and iconic work", 250000);
  add_item("The Persistence of Memory", "A surrealist masterpiece", 150000);
  add_item("Water Lilies", "A series of beautiful and serene paintings", 100000);

  add_bid(1, "John Smith", 1100000);
  add_bid(2, "Jane Doe", 550000);
  add_bid(3, "Peter Jones", 260000);
  add_bid(4, "Mary Brown", 160000);
  add_bid(5, "Tom White", 110000);

  print_items();

  return 0;
}