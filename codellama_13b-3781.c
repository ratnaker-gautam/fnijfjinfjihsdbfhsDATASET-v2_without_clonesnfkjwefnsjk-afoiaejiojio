//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: Dennis Ritchie
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <time.h>
  #include <stdbool.h>

  #define MAX_PRODUCTS 100
  #define MAX_WAREHOUSES 10

  typedef struct {
    char name[50];
    int quantity;
    float price;
  } Product;

  typedef struct {
    char name[50];
    Product products[MAX_PRODUCTS];
    int num_products;
  } Warehouse;

  Warehouse warehouses[MAX_WAREHOUSES];

  void init_warehouses(Warehouse warehouses[]) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
      strcpy(warehouses[i].name, "Warehouse ");
      sprintf(warehouses[i].name + 9, "%d", i + 1);
      warehouses[i].num_products = 0;
    }
  }

  void add_product(Warehouse warehouses[], int warehouse_index, char *name, int quantity, float price) {
    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    product.price = price;
    warehouses[warehouse_index].products[warehouses[warehouse_index].num_products] = product;
    warehouses[warehouse_index].num_products++;
  }

  void display_warehouse(Warehouse warehouse) {
    printf("Warehouse %s\n", warehouse.name);
    for (int i = 0; i < warehouse.num_products; i++) {
      printf("  %s: %d x %0.2f\n", warehouse.products[i].name, warehouse.products[i].quantity, warehouse.products[i].price);
    }
  }

  void display_warehouses(Warehouse warehouses[]) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
      display_warehouse(warehouses[i]);
    }
  }

  int main() {
    init_warehouses(warehouses);
    add_product(warehouses, 0, "Apple", 100, 1.50);
    add_product(warehouses, 0, "Banana", 50, 0.75);
    add_product(warehouses, 1, "Orange", 75, 1.25);
    add_product(warehouses, 1, "Grapes", 150, 2.00);
    add_product(warehouses, 2, "Carrot", 100, 0.50);
    add_product(warehouses, 2, "Potato", 50, 0.25);
    display_warehouses(warehouses);
    return 0;
  }