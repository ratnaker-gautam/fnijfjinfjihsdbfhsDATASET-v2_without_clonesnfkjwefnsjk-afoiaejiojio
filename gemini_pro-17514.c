//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[100];
  int quantity;
  float price;
} product;

product inventory[100];
int inventory_count = 0;

void add_product(char *name, int quantity, float price) {
  strcpy(inventory[inventory_count].name, name);
  inventory[inventory_count].quantity = quantity;
  inventory[inventory_count].price = price;
  inventory_count++;
}

void print_inventory() {
  for (int i = 0; i < inventory_count; i++) {
    printf("%s: %d, $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

void search_product(char *name) {
  for (int i = 0; i < inventory_count; i++) {
    if (strcmp(inventory[i].name, name) == 0) {
      printf("%s: %d, $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
      return;
    }
  }
  printf("Product not found.\n");
}

void delete_product(char *name) {
  for (int i = 0; i < inventory_count; i++) {
    if (strcmp(inventory[i].name, name) == 0) {
      for (int j = i; j < inventory_count - 1; j++) {
        inventory[j] = inventory[j + 1];
      }
      inventory_count--;
      return;
    }
  }
  printf("Product not found.\n");
}

int main() {
  while (1) {
    printf("\n1. Add product\n");
    printf("2. Print inventory\n");
    printf("3. Search product\n");
    printf("4. Delete product\n");
    printf("5. Quit\n");
    printf("Enter your choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        char name[100];
        int quantity;
        float price;
        printf("Enter product name: ");
        scanf(" %[^\n]", name);
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        printf("Enter price: ");
        scanf("%f", &price);
        add_product(name, quantity, price);
        break;
      case 2:
        print_inventory();
        break;
      case 3:
        char search_name[100];
        printf("Enter product name to search: ");
        scanf(" %[^\n]", search_name);
        search_product(search_name);
        break;
      case 4:
        char delete_name[100];
        printf("Enter product name to delete: ");
        scanf(" %[^\n]", delete_name);
        delete_product(delete_name);
        break;
      case 5:
        return 0;
      default:
        printf("Invalid choice\n");
    }
  }

  return 0;
}