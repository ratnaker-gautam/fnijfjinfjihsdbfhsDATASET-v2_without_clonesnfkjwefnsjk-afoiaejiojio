//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct bid {
  int price;
  char* name;
  int bid_id;
};

int compare_bids(const void* a, const void* b) {
  const struct bid* bid1 = (const struct bid*)a;
  const struct bid* bid2 = (const struct bid*)b;

  if (bid1->price > bid2->price) {
    return -1;
  } else if (bid1->price < bid2->price) {
    return 1;
  } else {
    return 0;
  }
}

void add_bid(struct bid* bid_list, int* bid_count, char* name, int price) {
  struct bid new_bid;
  new_bid.name = name;
  new_bid.price = price;
  new_bid.bid_id = (*bid_count)++;

  bid_list[new_bid.bid_id] = new_bid;
}

void print_bids(struct bid* bid_list, int bid_count) {
  for (int i = 0; i < bid_count; i++) {
    printf("Bid %d: %s (%d)\n", i + 1, bid_list[i].name, bid_list[i].price);
  }
}

int main() {
  struct bid bid_list[100];
  int bid_count = 0;

  add_bid(bid_list, &bid_count, "Alice", 100);
  add_bid(bid_list, &bid_count, "Bob", 150);
  add_bid(bid_list, &bid_count, "Charlie", 200);

  qsort(bid_list, bid_count, sizeof(struct bid), compare_bids);

  print_bids(bid_list, bid_count);

  return 0;
}