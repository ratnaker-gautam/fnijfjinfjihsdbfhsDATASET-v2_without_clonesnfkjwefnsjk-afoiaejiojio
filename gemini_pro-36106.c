//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the structure of a diary entry
typedef struct {
  char date[11];
  char title[32];
  char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

// Define the array of diary entries
DiaryEntry entries[MAX_ENTRIES];

// Define the current number of diary entries
int numEntries = 0;

// Function to add a new diary entry
void addEntry() {
  // Get the date of the new entry
  printf("Enter the date (YYYY-MM-DD): ");
  scanf("%s", entries[numEntries].date);

  // Get the title of the new entry
  printf("Enter the title: ");
  scanf("%s", entries[numEntries].title);

  // Get the entry text
  printf("Enter the entry: ");
  scanf("%s", entries[numEntries].entry);

  // Increment the number of diary entries
  numEntries++;
}

// Function to edit an existing diary entry
void editEntry() {
  // Get the index of the entry to edit
  int index;
  printf("Enter the index of the entry to edit: ");
  scanf("%d", &index);

  // Get the new date of the entry
  printf("Enter the new date (YYYY-MM-DD): ");
  scanf("%s", entries[index].date);

  // Get the new title of the entry
  printf("Enter the new title: ");
  scanf("%s", entries[numEntries].title);

  // Get the new entry text
  printf("Enter the new entry: ");
  scanf("%s", entries[numEntries].entry);
}

// Function to delete an existing diary entry
void deleteEntry() {
  // Get the index of the entry to delete
  int index;
  printf("Enter the index of the entry to delete: ");
  scanf("%d", &index);

  // Shift all the entries after the deleted entry to the left
  for (int i = index; i < numEntries - 1; i++) {
    entries[i] = entries[i + 1];
  }

  // Decrement the number of diary entries
  numEntries--;
}

// Function to print all the diary entries
void printEntries() {
  for (int i = 0; i < numEntries; i++) {
    printf("Entry %d:\n", i + 1);
    printf("Date: %s\n", entries[i].date);
    printf("Title: %s\n", entries[i].title);
    printf("Entry: %s\n\n", entries[i].entry);
  }
}

// Main function
int main() {
  // Add some sample diary entries
  strcpy(entries[0].date, "2023-01-01");
  strcpy(entries[0].title, "New Year's Day");
  strcpy(entries[0].entry, "I woke up this morning feeling refreshed and excited for the new year. I'm grateful for all the good things in my life, and I'm looking forward to what the future holds.");

  strcpy(entries[1].date, "2023-01-02");
  strcpy(entries[1].title, "First day of work");
  strcpy(entries[1].entry, "I started my new job today, and it's going well so far. I'm learning a lot and meeting new people. I'm excited to see what the future holds.");

  // Print a welcome message
  printf("Welcome to your digital diary!\n");

  // Get the user's input
  int choice;
  do {
    printf("\n1. Add a new entry\n");
    printf("2. Edit an existing entry\n");
    printf("3. Delete an existing entry\n");
    printf("4. Print all entries\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        addEntry();
        break;
      case 2:
        editEntry();
        break;
      case 3:
        deleteEntry();
        break;
      case 4:
        printEntries();
        break;
      case 5:
        printf("Goodbye!\n");
        break;
      default:
        printf("Invalid choice.\n");
    }
  } while (choice != 5);

  return 0;
}