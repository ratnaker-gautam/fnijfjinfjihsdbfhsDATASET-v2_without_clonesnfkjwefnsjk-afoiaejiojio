//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
  char name[50];
  int price;
  int num_bids;
  char bids[MAX_BIDS][50];
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int price) {
  strcpy(items[num_items].name, name);
  items[num_items].price = price;
  items[num_items].num_bids = 0;
  num_items++;
}

void print_items() {
  for (int i = 0; i < num_items; i++) {
    printf("%s: %d\n", items[i].name, items[i].price);
  }
}

void place_bid(char *item_name, char *bidder_name, int bid_amount) {
  for (int i = 0; i < num_items; i++) {
    if (strcmp(items[i].name, item_name) == 0) {
      if (items[i].num_bids < MAX_BIDS) {
        strcpy(items[i].bids[items[i].num_bids], bidder_name);
        items[i].num_bids++;
        printf("Bid placed successfully!\n");
        return;
      } else {
        printf("Sorry, the maximum number of bids has been reached for this item.\n");
        return;
      }
    }
  }
  printf("Sorry, the item you specified does not exist.\n");
}

void print_bids(char *item_name) {
  for (int i = 0; i < num_items; i++) {
    if (strcmp(items[i].name, item_name) == 0) {
      printf("Bids for %s:\n", item_name);
      for (int j = 0; j < items[i].num_bids; j++) {
        printf("%s\n", items[i].bids[j]);
      }
      return;
    }
  }
  printf("Sorry, the item you specified does not exist.\n");
}

int main() {
  srand(time(NULL));
  add_item("Painting", 100);
  add_item("Sculpture", 200);
  add_item("Vase", 50);
  add_item("Rug", 150);
  add_item("Lamp", 75);

  while (1) {
    printf("Welcome to the Digital Auction System!\n");
    printf("------------------------------------\n");
    printf("1. List items\n");
    printf("2. Place bid\n");
    printf("3. Print bids\n");
    printf("4. Exit\n");
    printf("------------------------------------\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        print_items();
        break;
      case 2:
        char item_name[50];
        char bidder_name[50];
        int bid_amount;
        printf("Enter the name of the item you want to bid on: ");
        scanf("%s", item_name);
        printf("Enter your name: ");
        scanf("%s", bidder_name);
        printf("Enter your bid amount: ");
        scanf("%d", &bid_amount);
        place_bid(item_name, bidder_name, bid_amount);
        break;
      case 3:
        char item_name2[50];
        printf("Enter the name of the item you want to see the bids for: ");
        scanf("%s", item_name2);
        print_bids(item_name2);
        break;
      case 4:
        exit(0);
      default:
        printf("Invalid choice. Please try again.\n");
    }
  }

  return 0;
}