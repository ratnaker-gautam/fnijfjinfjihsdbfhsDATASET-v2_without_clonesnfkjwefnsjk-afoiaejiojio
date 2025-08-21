//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct product
{
  char name[50];
  int quantity;
  float price;
} product;

// Define the inventory array
product inventory[100];

// Define the number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(char *name, int quantity, float price)
{
  // Check if the inventory is full
  if (num_products >= 100)
  {
    printf("Error: Inventory is full.\n");
    return;
  }

  // Add the product to the inventory
  strcpy(inventory[num_products].name, name);
  inventory[num_products].quantity = quantity;
  inventory[num_products].price = price;

  // Increment the number of products in the inventory
  num_products++;
}

// Function to remove a product from the inventory
void remove_product(char *name)
{
  // Find the index of the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++)
  {
    if (strcmp(inventory[i].name, name) == 0)
    {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1)
  {
    printf("Error: Product not found.\n");
    return;
  }

  // Remove the product from the inventory
  for (int i = index; i < num_products - 1; i++)
  {
    strcpy(inventory[i].name, inventory[i + 1].name);
    inventory[i].quantity = inventory[i + 1].quantity;
    inventory[i].price = inventory[i + 1].price;
  }

  // Decrement the number of products in the inventory
  num_products--;
}

// Function to update the quantity of a product in the inventory
void update_quantity(char *name, int quantity)
{
  // Find the index of the product in the inventory
  int index = -1;
  for (int i = 0; i < num_products; i++)
  {
    if (strcmp(inventory[i].name, name) == 0)
    {
      index = i;
      break;
    }
  }

  // Check if the product was found
  if (index == -1)
  {
    printf("Error: Product not found.\n");
    return;
  }

  // Update the quantity of the product
  inventory[index].quantity = quantity;
}

// Function to print the inventory
void print_inventory()
{
  printf("Inventory:\n");
  for (int i = 0; i < num_products; i++)
  {
    printf("%s %d %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

// Function to get the total value of the inventory
float get_total_value()
{
  float total_value = 0.0;
  for (int i = 0; i < num_products; i++)
  {
    total_value += inventory[i].quantity * inventory[i].price;
  }
  return total_value;
}

// Main function
int main()
{
  // Add some products to the inventory
  add_product("Apple", 10, 1.0);
  add_product("Orange", 20, 1.5);
  add_product("Banana", 30, 2.0);

  // Print the inventory
  print_inventory();

  // Get the total value of the inventory
  float total_value = get_total_value();

  // Print the total value of the inventory
  printf("Total value: %.2f\n", total_value);

  // Remove a product from the inventory
  remove_product("Apple");

  // Print the inventory
  print_inventory();

  // Update the quantity of a product in the inventory
  update_quantity("Orange", 50);

  // Print the inventory
  print_inventory();

  return 0;
}