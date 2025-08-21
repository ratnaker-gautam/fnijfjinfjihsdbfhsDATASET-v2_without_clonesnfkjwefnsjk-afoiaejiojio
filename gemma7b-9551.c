//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

struct Product {
  char name[20];
  int quantity;
  float price;
};

void updateInventory(struct Product *products, int numProducts) {
  int i;
  for (i = 0; i < numProducts; i++) {
    printf("Enter the name of the product: ");
    scanf("%s", products[i].name);

    printf("Enter the quantity of the product: ");
    scanf("%d", &products[i].quantity);

    printf("Enter the price of the product: ");
    scanf("%f", &products[i].price);
  }
}

int main() {
  struct Product products[100];
  int numProducts = 0;

  printf("Welcome to the Inventory Management System!\n");

  while (1) {
    printf("Enter 'add' to add a product, 'list' to list products, or 'exit' to exit: ");
    char command;
    scanf(" %c", &command);

    switch (command) {
      case 'a':
        products[numProducts].name[0] = '\0';
        updateInventory(products, numProducts);
        numProducts++;
        break;
      case 'l':
        listProducts(products, numProducts);
        break;
      case 'e':
        exit(0);
    }
  }

  return 0;
}

void listProducts(struct Product *products, int numProducts) {
  int i;
  for (i = 0; i < numProducts; i++) {
    printf("%s: %d, $%.2f\n", products[i].name, products[i].quantity, products[i].price);
  }
}