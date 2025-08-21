//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Excited Medical Store Management System!

// Declare our inventory of medicines!
struct medicine {
  char name[50];
  int quantity;
  float price;
};

// Our amazing inventory array!
struct medicine inventory[100];

// Current number of medicines in stock!
int num_medicines = 0;

// Function to add a new medicine to our inventory!
void add_medicine() {
  printf("Yay! Adding a new medicine to our awesome inventory!\n");
  printf("What's the name of this miracle cure? ");
  scanf("%s", inventory[num_medicines].name);

  printf("How many of these magical potions do we have? ");
  scanf("%d", &inventory[num_medicines].quantity);

  printf("And what's the price for this elixir of life? ");
  scanf("%f", &inventory[num_medicines].price);

  num_medicines++;

  printf("Woohoo! We've got a new medicine in stock!\n");
}

// Function to sell a medicine from our inventory!
void sell_medicine() {
  printf("Oh no! Someone's not feeling well. Let's sell them some medicine!\n");
  char medicine_name[50];
  int quantity;

  printf("What medicine are they looking for? ");
  scanf("%s", medicine_name);

  printf("How many do they need? ");
  scanf("%d", &quantity);

  // Find the medicine in our inventory!
  int i;
  for (i = 0; i < num_medicines; i++) {
    if (strcmp(inventory[i].name, medicine_name) == 0) {
      break;
    }
  }

  // Check if we have enough in stock!
  if (inventory[i].quantity < quantity) {
    printf("Oops! We don't have that many in stock. Sorry!\n");
    return;
  }

  // Update our inventory!
  inventory[i].quantity -= quantity;

  // Calculate the total price!
  float total_price = quantity * inventory[i].price;

  printf("Here you go! That will be $%.2f.\n", total_price);
}

// Function to print our inventory!
void print_inventory() {
  printf("Ta-da! Here's our incredible inventory!\n");
  for (int i = 0; i < num_medicines; i++) {
    printf("%s: %d, $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
  }
}

// Main function to start our medical store management system!
int main() {
  printf("Welcome to our super cool Medical Store Management System!\n");

  // Add some initial medicines to our inventory!
  strcpy(inventory[0].name, "Paracetamol");
  inventory[0].quantity = 100;
  inventory[0].price = 10.0;

  strcpy(inventory[1].name, "Ibuprofen");
  inventory[1].quantity = 50;
  inventory[1].price = 15.0;

  strcpy(inventory[2].name, "Aspirin");
  inventory[2].quantity = 25;
  inventory[2].price = 5.0;

  num_medicines = 3;

  // Loop to keep our system running!
  while (1) {
    printf("What do you want to do today?\n");
    printf("1. Add a new medicine\n");
    printf("2. Sell a medicine\n");
    printf("3. Print our inventory\n");
    printf("4. Exit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        add_medicine();
        break;
      case 2:
        sell_medicine();
        break;
      case 3:
        print_inventory();
        break;
      case 4:
        printf("Thanks for using our Medical Store Management System! Bye!\n");
        return 0;
      default:
        printf("Invalid choice. Please choose again.\n");
    }
  }

  return 0;
}