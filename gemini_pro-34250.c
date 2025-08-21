//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  char *description;
  int starting_bid;
  int current_bid;
  char *highest_bidder;
  int num_bids;
} item;

int main() {
  // Initialize the auction system
  item items[100];
  int num_items = 0;

  // Load items from a file
  FILE *file = fopen("items.txt", "r");
  if (file == NULL) {
    printf("Error opening file\n");
    return 1;
  }
  while (!feof(file)) {
    char *name = malloc(100);
    char *description = malloc(100);
    int starting_bid;
    fscanf(file, "%s %s %d\n", name, description, &starting_bid);
    items[num_items].name = name;
    items[num_items].description = description;
    items[num_items].starting_bid = starting_bid;
    items[num_items].current_bid = starting_bid;
    items[num_items].highest_bidder = NULL;
    items[num_items].num_bids = 0;
    num_items++;
  }
  fclose(file);

  // Start the auction
  int running = 1;
  while (running) {
    // Display the items
    for (int i = 0; i < num_items; i++) {
      printf("Item %d:\n", i + 1);
      printf("Name: %s\n", items[i].name);
      printf("Description: %s\n", items[i].description);
      printf("Starting bid: %d\n", items[i].starting_bid);
      printf("Current bid: %d\n", items[i].current_bid);
      if (items[i].highest_bidder != NULL) {
        printf("Highest bidder: %s\n", items[i].highest_bidder);
      }
      printf("Number of bids: %d\n", items[i].num_bids);
      printf("\n");
    }

    // Get the user's input
    int item_number;
    int bid_amount;
    printf("Enter the number of the item you want to bid on: ");
    scanf("%d", &item_number);
    printf("Enter the amount of your bid: ");
    scanf("%d", &bid_amount);

    // Process the user's input
    item *item = &items[item_number - 1];
    if (bid_amount >= item->current_bid) {
      item->current_bid = bid_amount;
      if (item->highest_bidder != NULL) {
        free(item->highest_bidder);
      }
      item->highest_bidder = malloc(100);
      strcpy(item->highest_bidder, "User");
      item->num_bids++;
    } else {
      printf("Your bid is too low.\n");
    }

    // Check if the auction is over
    running = 0;
    for (int i = 0; i < num_items; i++) {
      if (items[i].num_bids == 0) {
        running = 1;
      }
    }
  }

  // End the auction
  printf("The auction is over.\n");
  for (int i = 0; i < num_items; i++) {
    printf("Item %d:\n", i + 1);
    printf("Name: %s\n", items[i].name);
    printf("Description: %s\n", items[i].description);
    printf("Starting bid: %d\n", items[i].starting_bid);
    printf("Current bid: %d\n", items[i].current_bid);
    if (items[i].highest_bidder != NULL) {
      printf("Highest bidder: %s\n", items[i].highest_bidder);
    }
    printf("Number of bids: %d\n", items[i].num_bids);
    printf("\n");
  }

  // Free memory
  for (int i = 0; i < num_items; i++) {
    free(items[i].name);
    free(items[i].description);
    if (items[i].highest_bidder != NULL) {
      free(items[i].highest_bidder);
    }
  }

  return 0;
}