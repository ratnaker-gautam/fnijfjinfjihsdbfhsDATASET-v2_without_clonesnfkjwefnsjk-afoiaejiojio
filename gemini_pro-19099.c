//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item struct
typedef struct {
  int id;
  char name[50];
  float reserve_price;
  float current_bid;
  char owner[50];
} Item;

// User struct
typedef struct {
  int id;
  char name[50];
  float balance;
} User;

// Function to create a new item
Item* create_item(int id, char* name, float reserve_price) {
  Item* item = malloc(sizeof(Item));
  item->id = id;
  strcpy(item->name, name);
  item->reserve_price = reserve_price;
  item->current_bid = 0;
  strcpy(item->owner, "None");
  return item;
}

// Function to create a new user
User* create_user(int id, char* name, float balance) {
  User* user = malloc(sizeof(User));
  user->id = id;
  strcpy(user->name, name);
  user->balance = balance;
  return user;
}

// Function to place a bid on an item
int place_bid(Item* item, User* user, float bid) {
  // Check if the bid is valid
  if (bid <= item->current_bid) {
    printf("Invalid bid: Bid must be higher than the current bid.\n");
    return 0;
  }
  if (bid < item->reserve_price) {
    printf("Invalid bid: Bid must be higher than the reserve price.\n");
    return 0;
  }
  if (bid > user->balance) {
    printf("Invalid bid: Bid must be less than or equal to your balance.\n");
    return 0;
  }

  // Update the item's current bid and owner
  item->current_bid = bid;
  strcpy(item->owner, user->name);

  // Deduct the bid amount from the user's balance
  user->balance -= bid;

  return 1;
}

// Function to print the item details
void print_item(Item* item) {
  printf("Item ID: %d\n", item->id);
  printf("Item Name: %s\n", item->name);
  printf("Reserve Price: %.2f\n", item->reserve_price);
  printf("Current Bid: %.2f\n", item->current_bid);
  printf("Owner: %s\n", item->owner);
  printf("\n");
}

// Function to print the user details
void print_user(User* user) {
  printf("User ID: %d\n", user->id);
  printf("User Name: %s\n", user->name);
  printf("Balance: %.2f\n", user->balance);
  printf("\n");
}

// Main function
int main() {
  // Create some items
  Item* item1 = create_item(1, "iPhone 13 Pro Max", 999.99);
  Item* item2 = create_item(2, "Apple Watch Series 7", 399.99);
  Item* item3 = create_item(3, "MacBook Air M1", 999.99);

  // Create some users
  User* user1 = create_user(1, "John Doe", 1000.00);
  User* user2 = create_user(2, "Jane Doe", 500.00);

  // Print the item details
  printf("Available Items:\n");
  print_item(item1);
  print_item(item2);
  print_item(item3);

  // Get the user's input
  int choice;
  do {
    printf("\n1. Place Bid\n2. Print Item Details\n3. Print User Details\n4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        // Get the item ID and the bid amount
        int item_id;
        float bid;
        printf("Enter the item ID: ");
        scanf("%d", &item_id);
        printf("Enter your bid amount: ");
        scanf("%f", &bid);

        // Find the item by its ID
        Item* item = NULL;
        if (item_id == 1) {
          item = item1;
        } else if (item_id == 2) {
          item = item2;
        } else if (item_id == 3) {
          item = item3;
        }

        // If the item was found, place the bid
        if (item != NULL) {
          if (place_bid(item, user1, bid)) {
            printf("Bid placed successfully.\n");
          }
        } else {
          printf("Invalid item ID.\n");
        }
        break;
      case 2:
        // Get the item ID
        printf("Enter the item ID: ");
        scanf("%d", &item_id);

        // Find the item by its ID
        item = NULL;
        if (item_id == 1) {
          item = item1;
        } else if (item_id == 2) {
          item = item2;
        } else if (item_id == 3) {
          item = item3;
        }

        // If the item was found, print its details
        if (item != NULL) {
          print_item(item);
        } else {
          printf("Invalid item ID.\n");
        }
        break;
      case 3:
        // Get the user ID
        int user_id;
        printf("Enter the user ID: ");
        scanf("%d", &user_id);

        // Find the user by its ID
        User* user = NULL;
        if (user_id == 1) {
          user = user1;
        } else if (user_id == 2) {
          user = user2;
        }

        // If the user was found, print its details
        if (user != NULL) {
          print_user(user);
        } else {
          printf("Invalid user ID.\n");
        }
        break;
      case 4:
        // Exit the program
        break;
      default:
        // Invalid choice
        printf("Invalid choice. Please enter a number between 1 and 4.\n");
    }
  } while (choice != 4);

  return 0;
}