//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PRODUCTS 100
#define MAX_STORAGE 1000

struct product {
  int id;
  char name[20];
  int quantity;
};

struct storage {
  int id;
  int capacity;
  struct product products[MAX_PRODUCTS];
};

struct warehouse {
  int id;
  int total_storage;
  struct storage storage[MAX_STORAGE];
};

void print_product(struct product *product) {
  printf("Product ID: %d\n", product->id);
  printf("Product Name: %s\n", product->name);
  printf("Quantity: %d\n", product->quantity);
}

void print_storage(struct storage *storage) {
  printf("Storage ID: %d\n", storage->id);
  printf("Capacity: %d\n", storage->capacity);
  for (int i = 0; i < MAX_PRODUCTS; i++) {
    print_product(&storage->products[i]);
  }
}

void print_warehouse(struct warehouse *warehouse) {
  printf("Warehouse ID: %d\n", warehouse->id);
  printf("Total Storage: %d\n", warehouse->total_storage);
  for (int i = 0; i < MAX_STORAGE; i++) {
    print_storage(&warehouse->storage[i]);
  }
}

int main() {
  struct warehouse warehouse = {
    .id = 1,
    .total_storage = 1000,
  };

  struct storage storage1 = {
    .id = 1,
    .capacity = 500,
  };
  struct storage storage2 = {
    .id = 2,
    .capacity = 300,
  };
  struct storage storage3 = {
    .id = 3,
    .capacity = 200,
  };

  struct product product1 = {
    .id = 1,
    .name = "Apple",
    .quantity = 100,
  };
  struct product product2 = {
    .id = 2,
    .name = "Banana",
    .quantity = 200,
  };
  struct product product3 = {
    .id = 3,
    .name = "Orange",
    .quantity = 300,
  };

  warehouse.storage[0] = storage1;
  warehouse.storage[1] = storage2;
  warehouse.storage[2] = storage3;

  storage1.products[0] = product1;
  storage1.products[1] = product2;
  storage2.products[0] = product2;
  storage3.products[0] = product3;

  print_warehouse(&warehouse);

  return 0;
}