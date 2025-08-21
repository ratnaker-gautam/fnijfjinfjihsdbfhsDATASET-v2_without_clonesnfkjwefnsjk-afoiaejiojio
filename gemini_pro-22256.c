//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a diary entry
typedef struct diary_entry {
  char *title;
  char *body;
  struct tm *timestamp;
} diary_entry;

// Create a new diary entry
diary_entry *create_entry(char *title, char *body) {
  // Allocate memory for the entry
  diary_entry *entry = malloc(sizeof(diary_entry));
  if (entry == NULL) {
    return NULL;
  }

  // Copy the title and body into the entry
  entry->title = strdup(title);
  entry->body = strdup(body);

  // Get the current time and store it in the entry
  time_t now;
  time(&now);
  entry->timestamp = localtime(&now);

  // Return the entry
  return entry;
}

// Free a diary entry
void free_entry(diary_entry *entry) {
  // Free the title and body
  free(entry->title);
  free(entry->body);

  // Free the entry itself
  free(entry);
}

// Print a diary entry
void print_entry(diary_entry *entry) {
  // Print the title and body
  printf("%s\n", entry->title);
  printf("%s\n", entry->body);

  // Print the timestamp
  printf("%s", asctime(entry->timestamp));
}

// Main function
int main() {
  // Create a new diary entry
  diary_entry *entry = create_entry("My First Entry", "This is my first entry in my digital diary.");

  // Print the entry
  print_entry(entry);

  // Free the entry
  free_entry(entry);

  return 0;
}