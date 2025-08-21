//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Welcome message
void welcome() {
  printf("\n*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*");
  printf("\n\t\t\tWELCOME!\n");
  printf("\n*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*");
  printf("\nTo our Product Inventory System!");
  printf("\nHere you can manage your products with ease!");
  printf("\n\nLet's get started!\n");
}

// Product struct
typedef struct product {
  int id;
  char name[50];
  int quantity;
  float price;
} product;

// Node struct for linked list
typedef struct node {
  product data;
  struct node *next;
} node;

// Head node for linked list
node *head = NULL;

// Add product to inventory
void add_product(product new_product) {
  node *temp = (node *)malloc(sizeof(node));
  temp->data = new_product;
  temp->next = NULL;

  if (head == NULL) {
    head = temp;
  } else {
    node *ptr = head;
    while (ptr->next != NULL) {
      ptr = ptr->next;
    }
    ptr->next = temp;
  }
  printf("\nProduct added successfully!\n");
}

// Delete product from inventory
void delete_product(int id) {
  if (head == NULL) {
    printf("\nInventory is empty!\n");
    return;
  }

  node *ptr = head;
  node *prev = NULL;

  while (ptr != NULL) {
    if (ptr->data.id == id) {
      if (ptr == head) {
        head = head->next;
      } else {
        prev->next = ptr->next;
      }
      free(ptr);
      printf("\nProduct deleted successfully!\n");
      return;
    }
    prev = ptr;
    ptr = ptr->next;
  }
  printf("\nProduct not found!\n");
}

// Search product in inventory and return the node
node *search_product(int id) {
  if (head == NULL) {
    return NULL;
  }

  node *ptr = head;

  while (ptr != NULL) {
    if (ptr->data.id == id) {
      return ptr;
    }
    ptr = ptr->next;
  }
  return NULL;
}

// Update product in inventory
void update_product(int id, product updated_product) {
  node *ptr = search_product(id);
  if (ptr == NULL) {
    printf("\nProduct not found!\n");
    return;
  }

  ptr->data = updated_product;
  printf("\nProduct updated successfully!\n");
}

// Display inventory
void display_inventory() {
  if (head == NULL) {
    printf("\nInventory is empty!\n");
    return;
  }

  printf("\n\t\t\tINVENTORY\n\n");
  printf("---------------------------------------------------------------------\n");
  printf("%-10s\t%-30s\t%-10s\t%-10s\n", "ID", "Name", "Quantity", "Price");
  printf("---------------------------------------------------------------------\n");

  node *ptr = head;
  while (ptr != NULL) {
    printf("%-10d\t%-30s\t%-10d\t%-10.2f\n", ptr->data.id, ptr->data.name, ptr->data.quantity, ptr->data.price);
    ptr = ptr->next;
  }
  printf("---------------------------------------------------------------------\n");
}

// Main function
int main() {
  welcome();

  int choice;
  do {
    // Display menu
    printf("\n\n\t\t\tMENU\n\n");
    printf("1. Add Product\n");
    printf("2. Delete Product\n");
    printf("3. Search Product\n");
    printf("4. Update Product\n");
    printf("5. Display Inventory\n");
    printf("6. Exit\n");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    // Process user choice
    switch (choice) {
      case 1:
        product new_product;
        printf("\nEnter product ID: ");
        scanf("%d", &new_product.id);
        printf("Enter product name: ");
        scanf(" %[^\n]", new_product.name);
        printf("Enter product quantity: ");
        scanf("%d", &new_product.quantity);
        printf("Enter product price: ");
        scanf("%f", &new_product.price);
        add_product(new_product);
        break;
      case 2:
        int id;
        printf("\nEnter product ID to delete: ");
        scanf("%d", &id);
        delete_product(id);
        break;
      case 3:
        int search_id;
        printf("\nEnter product ID to search: ");
        scanf("%d", &search_id);
        node *ptr = search_product(search_id);
        if (ptr != NULL) {
          printf("\nProduct found!\n");
          printf("ID: %d\n", ptr->data.id);
          printf("Name: %s\n", ptr->data.name);
          printf("Quantity: %d\n", ptr->data.quantity);
          printf("Price: %.2f\n", ptr->data.price);
        } else {
          printf("\nProduct not found!\n");
        }
        break;
      case 4:
        int update_id;
        product updated_product;
        printf("\nEnter product ID to update: ");
        scanf("%d", &update_id);
        printf("\nEnter new product name: ");
        scanf(" %[^\n]", updated_product.name);
        printf("Enter new product quantity: ");
        scanf("%d", &updated_product.quantity);
        printf("Enter new product price: ");
        scanf("%f", &updated_product.price);
        update_product(update_id, updated_product);
        break;
      case 5:
        display_inventory();
        break;
      case 6:
        printf("\nThank you for using our Product Inventory System!\n");
        break;
      default:
        printf("\nInvalid choice!\n");
    }
  } while (choice != 6);

  return 0;
}