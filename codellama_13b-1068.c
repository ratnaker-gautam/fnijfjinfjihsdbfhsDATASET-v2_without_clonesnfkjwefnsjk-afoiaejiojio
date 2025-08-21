//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: inquisitive
/*
 * Medical Store Management System
 *
 * This program manages a medical store and its inventory.
 * It allows users to view and manage the inventory, place orders, and track the status of orders.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the inventory structure
struct inventory {
  char *name;
  int quantity;
  float price;
};

// Define the order structure
struct order {
  char *name;
  int quantity;
  float total_price;
  int status; // 0 = pending, 1 = fulfilled
};

// Define the user structure
struct user {
  char *username;
  char *password;
};

// Define the inventory array
struct inventory inventory[100];

// Define the order array
struct order orders[100];

// Define the user array
struct user users[100];

// Function to add an item to the inventory
void add_item(char *name, int quantity, float price) {
  int i;
  for (i = 0; i < 100; i++) {
    if (inventory[i].name == NULL) {
      inventory[i].name = name;
      inventory[i].quantity = quantity;
      inventory[i].price = price;
      break;
    }
  }
}

// Function to remove an item from the inventory
void remove_item(char *name) {
  int i;
  for (i = 0; i < 100; i++) {
    if (strcmp(inventory[i].name, name) == 0) {
      inventory[i].name = NULL;
      inventory[i].quantity = 0;
      inventory[i].price = 0.0;
      break;
    }
  }
}

// Function to add an order
void add_order(char *name, int quantity, float total_price) {
  int i;
  for (i = 0; i < 100; i++) {
    if (orders[i].name == NULL) {
      orders[i].name = name;
      orders[i].quantity = quantity;
      orders[i].total_price = total_price;
      orders[i].status = 0;
      break;
    }
  }
}

// Function to fulfill an order
void fulfill_order(char *name) {
  int i;
  for (i = 0; i < 100; i++) {
    if (strcmp(orders[i].name, name) == 0) {
      orders[i].status = 1;
      break;
    }
  }
}

// Function to add a user
void add_user(char *username, char *password) {
  int i;
  for (i = 0; i < 100; i++) {
    if (users[i].username == NULL) {
      users[i].username = username;
      users[i].password = password;
      break;
    }
  }
}

// Function to login a user
int login(char *username, char *password) {
  int i;
  for (i = 0; i < 100; i++) {
    if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
      return 1;
    }
  }
  return 0;
}

int main() {
  // Add some sample items to the inventory
  add_item("Penicillin", 100, 10.00);
  add_item("Band-Aid", 200, 5.00);
  add_item("Tylenol", 50, 20.00);

  // Add some sample orders
  add_order("Penicillin", 10, 100.00);
  add_order("Band-Aid", 20, 100.00);
  add_order("Tylenol", 5, 100.00);

  // Add some sample users
  add_user("John", "password123");
  add_user("Jane", "password456");

  // Login as John
  if (login("John", "password123")) {
    // Place an order for 20 Band-Aid
    add_order("Band-Aid", 20, 100.00);
    // Fulfill the order
    fulfill_order("Band-Aid");
  }

  // Login as Jane
  if (login("Jane", "password456")) {
    // Place an order for 10 Penicillin
    add_order("Penicillin", 10, 100.00);
    // Fulfill the order
    fulfill_order("Penicillin");
  }

  return 0;
}