//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: Romeo and Juliet
// Romeo and Juliet Product Inventory System

#include <stdio.h>
#include <string.h>

// Verona's finest products
typedef struct Product {
  char *name;
  int price;
  int quantity;
  char *description;
} Product;

// Our star-crossed lovers
Product romeo, juliet;

int main() {
  // Romeo, Romeo! Wherefore art thou Romeo?
  romeo.name = "Romeo's Potion";
  romeo.price = 500;
  romeo.quantity = 10;
  romeo.description = "A love potion that will make you fall head over heels.";

  // Juliet, Juliet! Denying thou art Juliet?
  juliet.name = "Juliet's Poison";
  juliet.price = 1000;
  juliet.quantity = 5;
  juliet.description = "A poison that will end your life in a swift and painless death.";

  // Verona's finest products now have a place to call home
  Product products[] = { romeo, juliet };

  // Let's make this system as poetic as possible
  printf("Welcome to Verona's finest product inventory system!\n");
  printf("We hope you find something that tickles your fancy.\n");

  // Display our star-crossed lovers to the world
  printf("Our featured products:\n");
  for (int i = 0; i < 2; i++) {
    printf("  %s: %s\n", products[i].name, products[i].description);
  }

  // Let's not forget about our other fine products
  printf("And here's the rest of our inventory:\n");
  for (int i = 2; i < sizeof(products) / sizeof(Product); i++) {
    printf("  %s: %s\n", products[i].name, products[i].description);
  }

  // Romeo and Juliet, together at last
  printf("Romeo and Juliet, together at last, in our inventory system.\n");
  printf("A match made in Verona, and now in your hands.\n");

  // A fitting end to a tragic tale
  printf("Thank you for shopping with us! We hope your products bring you joy or misery, depending on your intentions.\n");

  return 0;
}