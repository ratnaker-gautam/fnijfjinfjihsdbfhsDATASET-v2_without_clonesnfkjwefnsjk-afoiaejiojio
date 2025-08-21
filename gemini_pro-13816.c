//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define some constants
#define MAX_ENTRIES 100
#define MAX_DESCRIPTION_LENGTH 50
#define MAX_DATE_LENGTH 11

// Define a struct to store an expense entry
typedef struct {
  double amount;
  char description[MAX_DESCRIPTION_LENGTH];
  char date[MAX_DATE_LENGTH];
} expense_entry;

// Create an array of expense entries
expense_entry entries[MAX_ENTRIES];

// Initialize the number of entries to 0
int num_entries = 0;

// Define some functions
void add_entry(double amount, char *description, char *date);
void print_entries();
void save_entries(char *filename);
void load_entries(char *filename);

// Entry point of the program
int main() {
  // Print a welcome message
  printf("Welcome to the Retro Expense Tracker!\n");

  // Load the entries from a file
  load_entries("expenses.txt");

  // Get user input
  while (1) {
    // Print the menu
    printf("\n--------------------------------------------------\n");
    printf("1. Add an entry\n");
    printf("2. Print entries\n");
    printf("3. Save entries\n");
    printf("4. Quit\n");
    printf("--------------------------------------------------\n");

    // Get the user's choice
    int choice;
    scanf("%d", &choice);

    // Handle the user's choice
    switch (choice) {
      case 1:
        // Add an entry
        double amount;
        char description[MAX_DESCRIPTION_LENGTH];
        char date[MAX_DATE_LENGTH];

        printf("Enter the amount: ");
        scanf("%lf", &amount);

        printf("Enter the description: ");
        scanf(" %[^\n]", description);

        printf("Enter the date (YYYY-MM-DD): ");
        scanf(" %[^\n]", date);

        add_entry(amount, description, date);

        break;
      case 2:
        // Print the entries
        print_entries();

        break;
      case 3:
        // Save the entries
        save_entries("expenses.txt");

        break;
      case 4:
        // Quit the program
        return 0;
      default:
        // Invalid choice
        printf("Invalid choice\n");
    }
  }

  return 0;
}

// Add an entry to the array
void add_entry(double amount, char *description, char *date) {
  // Check if the array is full
  if (num_entries == MAX_ENTRIES) {
    printf("Error: The array is full\n");
    return;
  }

  // Add the entry to the array
  entries[num_entries].amount = amount;
  strcpy(entries[num_entries].description, description);
  strcpy(entries[num_entries].date, date);

  // Increment the number of entries
  num_entries++;
}

// Print the entries in the array
void print_entries() {
  // Print the header
  printf("--------------------------------------------------\n");
  printf("%-10s %-50s %-11s\n", "Amount", "Description", "Date");
  printf("--------------------------------------------------\n");

  // Print the entries
  for (int i = 0; i < num_entries; i++) {
    printf("%-10.2f %-50s %-11s\n", entries[i].amount, entries[i].description, entries[i].date);
  }

  // Print the footer
  printf("--------------------------------------------------\n");
}

// Save the entries to a file
void save_entries(char *filename) {
  // Open the file
  FILE *fp = fopen(filename, "w");
  if (fp == NULL) {
    printf("Error: Could not open file %s\n", filename);
    return;
  }

  // Write the entries to the file
  for (int i = 0; i < num_entries; i++) {
    fprintf(fp, "%lf,%s,%s\n", entries[i].amount, entries[i].description, entries[i].date);
  }

  // Close the file
  fclose(fp);

  // Print a success message
  printf("Entries saved to file %s\n", filename);
}

// Load the entries from a file
void load_entries(char *filename) {
  // Open the file
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Error: Could not open file %s\n", filename);
    return;
  }

  // Read the entries from the file
  while (!feof(fp)) {
    double amount;
    char description[MAX_DESCRIPTION_LENGTH];
    char date[MAX_DATE_LENGTH];

    fscanf(fp, "%lf,%[^,],%[^\n]\n", &amount, description, date);

    add_entry(amount, description, date);
  }

  // Close the file
  fclose(fp);

  // Print a success message
  printf("Entries loaded from file %s\n", filename);
}