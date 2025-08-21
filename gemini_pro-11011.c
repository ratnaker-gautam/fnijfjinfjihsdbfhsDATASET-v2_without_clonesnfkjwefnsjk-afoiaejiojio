//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[50];
  int quantity;
  float price;
} Product;

typedef struct {
  char name[50];
  int aisle;
  int shelf;
} Location;

typedef struct {
  Product product;
  Location location;
} InventoryItem;

InventoryItem inventory[] = {
  {"Apple", 10, 0.50},
  {"Banana", 20, 0.75},
  {"Orange", 30, 1.00},
  {"Grape", 40, 1.25},
  {"Strawberry", 50, 1.50}
};

int main() {
  int choice;

  do {
    printf("\nWarehouse Management System\n");
    printf("1. Add product\n");
    printf("2. Remove product\n");
    printf("3. Update product\n");
    printf("4. List products\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        addProduct();
        break;
      case 2:
        removeProduct();
        break;
      case 3:
        updateProduct();
        break;
      case 4:
        listProducts();
        break;
      case 5:
        exit(0);
        break;
      default:
        printf("Invalid choice!\n");
        break;
    }
  } while (choice != 5);

  return 0;
}

void addProduct() {
  Product product;
  Location location;

  printf("Enter product name: ");
  scanf("%s", product.name);
  printf("Enter product quantity: ");
  scanf("%d", &product.quantity);
  printf("Enter product price: ");
  scanf("%f", &product.price);
  printf("Enter location aisle: ");
  scanf("%d", &location.aisle);
  printf("Enter location shelf: ");
  scanf("%d", &location.shelf);

  InventoryItem item = {product, location};

  inventory[sizeof(inventory) / sizeof(InventoryItem)] = item;
}

void removeProduct() {
  char name[50];

  printf("Enter product name to remove: ");
  scanf("%s", name);

  for (int i = 0; i < sizeof(inventory) / sizeof(InventoryItem); i++) {
    if (strcmp(inventory[i].product.name, name) == 0) {
      for (int j = i; j < sizeof(inventory) / sizeof(InventoryItem) - 1; j++) {
        inventory[j] = inventory[j + 1];
      }
      break;
    }
  }
}

void updateProduct() {
  char name[50];
  int choice;

  printf("Enter product name to update: ");
  scanf("%s", name);

  for (int i = 0; i < sizeof(inventory) / sizeof(InventoryItem); i++) {
    if (strcmp(inventory[i].product.name, name) == 0) {
      do {
        printf("\nUpdate product\n");
        printf("1. Name\n");
        printf("2. Quantity\n");
        printf("3. Price\n");
        printf("4. Aisle\n");
        printf("5. Shelf\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
          case 1:
            printf("Enter new product name: ");
            scanf("%s", inventory[i].product.name);
            break;
          case 2:
            printf("Enter new product quantity: ");
            scanf("%d", &inventory[i].product.quantity);
            break;
          case 3:
            printf("Enter new product price: ");
            scanf("%f", &inventory[i].product.price);
            break;
          case 4:
            printf("Enter new location aisle: ");
            scanf("%d", &inventory[i].location.aisle);
            break;
          case 5:
            printf("Enter new location shelf: ");
            scanf("%d", &inventory[i].location.shelf);
            break;
          case 6:
            break;
          default:
            printf("Invalid choice!\n");
            break;
        }
      } while (choice != 6);
      break;
    }
  }
}

void listProducts() {
  printf("\nProducts\n");
  printf("%-20s%-10s%-10s%-10s%-10s\n", "Name", "Quantity", "Price", "Aisle", "Shelf");
  for (int i = 0; i < sizeof(inventory) / sizeof(InventoryItem); i++) {
    printf("%-20s%-10d%-10.2f%-10d%-10d\n", inventory[i].product.name, inventory[i].product.quantity, inventory[i].product.price, inventory[i].location.aisle, inventory[i].location.shelf);
  }
}