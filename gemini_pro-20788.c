//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare our trusty Expense Tracker structure
typedef struct expense {
  char *description; // What did we spend our hard-earned cash on?
  float amount;      // How much did it cost us, in glorious floating-point glory?
  struct expense *next; // Like a linked list, each expense points to the next one in line
} Expense;

// Our very own Expense Tracker, ready to keep tabs on our spending habits
Expense *head = NULL;

// Function prototypes, like a roadmap for our code
int add_expense(char *description, float amount);
int print_expenses();
int clear_expenses();

int main() {
  // Let's get this party started!
  printf("Welcome to the most awesome Expense Tracker ever!!!\n");

  // Time to add some expenses. Buckle up for the roller coaster of financial awareness!
  add_expense("Coffee and Croissants", 7.50);
  add_expense("New shoes (because the old ones had holes)", 59.99);
  add_expense("Groceries (to replenish our dwindling supplies)", 45.67);

  // Let's see what we've got so far. Time to unveil the spending secrets!
  printf("Here's a rundown of your expenses:\n");
  print_expenses();

  // Feeling a bit extravagant? Let's erase the slate clean and start over.
  clear_expenses();
  printf("Poof! Your expenses have vanished like magic! Fresh start, here we come!\n");

  return 0; // Mission accomplished! We're done tracking expenses for now.
}

// Function to add a new expense to our tracker. It's like adding a new item to our shopping list!
int add_expense(char *description, float amount) {
  // Let's create a brand-new expense structure to store our precious data
  Expense *new_expense = malloc(sizeof(Expense));
  if (new_expense == NULL) {
    printf("Oh no! We ran out of memory! Can't add that expense right now.\n");
    return -1; // Oops, something went wrong. Let's try again later!
  }

  // Initialize the new expense with the description and amount we received
  new_expense->description = strdup(description); // Let's copy the description to avoid any mishaps
  new_expense->amount = amount;
  new_expense->next = NULL; // For now, it's the last expense in line

  // Time to add it to the list!
  if (head == NULL) {
    head = new_expense; // If the list is empty, our new expense becomes the head honcho
  } else {
    Expense *current = head;
    while (current->next != NULL) { // Traverse the list until we reach the end
      current = current->next;
    }
    current->next = new_expense; // And there it is! Our new expense joins the party
  }

  return 0; // Success! We've added the expense to our tracker.
}

// Let's unveil the expenses we've been tracking. Time to show the money!
int print_expenses() {
  Expense *current = head; // Start from the beginning
  if (current == NULL) {
    printf("Whoa there! It looks like you haven't added any expenses yet. Time to start spending!\n");
    return 0; // Nothing to print, folks!
  }

  // Let's loop through the list and reveal the spending details
  while (current != NULL) {
    printf("%s: $%.2f\n", current->description, current->amount);
    current = current->next; // Onto the next expense in line
  }

  return 0; // Mission accomplished! We've printed all the expenses.
}

// Feeling a bit extravagant? Time to wipe the slate clean!
int clear_expenses() {
  Expense *current = head;
  while (current != NULL) {
    Expense *next = current->next; // Remember the next expense in line
    free(current->description); // Release the description memory
    free(current); // And say goodbye to the current expense
    current = next; // Move on to the next expense
  }

  head = NULL; // Reset the head pointer. Fresh start!

  return 0; // Success! We've cleared all the expenses.
}