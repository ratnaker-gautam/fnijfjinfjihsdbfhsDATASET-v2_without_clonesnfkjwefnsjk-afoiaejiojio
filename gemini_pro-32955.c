//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defines the maximum length of a diary entry.
#define MAX_ENTRY_LENGTH 1024

// Defines the maximum number of diary entries.
#define MAX_ENTRIES 100

// Structure to represent a diary entry.
typedef struct diary_entry {
  char title[MAX_ENTRY_LENGTH];
  char body[MAX_ENTRY_LENGTH];
  time_t timestamp;
} diary_entry;

// Array to store the diary entries.
diary_entry entries[MAX_ENTRIES];

// Index of the last diary entry.
int entry_index = -1;

// Function to add a new diary entry.
void add_entry(char *title, char *body) {
  // Increment the entry index.
  entry_index++;

  // Copy the title and body into the new entry.
  strcpy(entries[entry_index].title, title);
  strcpy(entries[entry_index].body, body);

  // Set the timestamp to the current time.
  entries[entry_index].timestamp = time(NULL);
}

// Function to edit an existing diary entry.
void edit_entry(int index, char *title, char *body) {
  // Copy the title and body into the existing entry.
  strcpy(entries[index].title, title);
  strcpy(entries[index].body, body);

  // Update the timestamp to the current time.
  entries[index].timestamp = time(NULL);
}

// Function to delete an existing diary entry.
void delete_entry(int index) {
  // Shift all the entries after the deleted entry to the left.
  for (int i = index + 1; i <= entry_index; i++) {
    entries[i - 1] = entries[i];
  }

  // Decrement the entry index.
  entry_index--;
}

// Function to list all the diary entries.
void list_entries() {
  // Iterate over all the diary entries.
  for (int i = 0; i <= entry_index; i++) {
    // Print the title and timestamp of the entry.
    printf("%s (%s)\n", entries[i].title, ctime(&entries[i].timestamp));
  }
}

// Function to get the body of a diary entry.
char *get_entry(int index) {
  // Return the body of the entry.
  return entries[index].body;
}

// Function to find a diary entry by title.
int find_entry(char *title) {
  // Iterate over all the diary entries.
  for (int i = 0; i <= entry_index; i++) {
    // Compare the title of the entry to the given title.
    if (strcmp(entries[i].title, title) == 0) {
      // Return the index of the entry.
      return i;
    }
  }

  // Return -1 if the entry is not found.
  return -1;
}

// Main function.
int main() {
  // Add some sample diary entries.
  add_entry("My First Entry", "This is my first diary entry.");
  add_entry("My Second Entry", "This is my second diary entry.");
  add_entry("My Third Entry", "This is my third diary entry.");

  // List all the diary entries.
  list_entries();

  // Get the body of the first diary entry.
  char *body = get_entry(0);

  // Print the body of the first diary entry.
  printf("%s\n", body);

  // Find the entry with the title "My Second Entry".
  int index = find_entry("My Second Entry");

  // Edit the entry with the title "My Second Entry".
  edit_entry(index, "My Second Entry (Edited)", "This is my second diary entry (edited).");

  // List all the diary entries again.
  list_entries();

  // Delete the entry with the title "My Third Entry".
  delete_entry(2);

  // List all the diary entries again.
  list_entries();

  return 0;
}