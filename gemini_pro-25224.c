//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Entry structure
typedef struct Entry {
  char date[11];
  char title[51];
  char body[1024];
} Entry;

// Linked list node
typedef struct Node {
  Entry entry;
  struct Node *next;
} Node;

// Global linked list head
Node *head = NULL;

// Create a new entry
Entry* create_entry(char *date, char *title, char *body) {
  Entry *entry = malloc(sizeof(Entry));
  strcpy(entry->date, date);
  strcpy(entry->title, title);
  strcpy(entry->body, body);
  return entry;
}

// Add an entry to the linked list
void add_entry(Entry *entry) {
  Node *new_node = malloc(sizeof(Node));
  new_node->entry = *entry;
  new_node->next = head;
  head = new_node;
}

// Print all entries
void print_entries() {
  Node *current = head;
  while (current != NULL) {
    printf("%s: %s\n", current->entry.date, current->entry.title);
    printf("%s\n", current->entry.body);
    printf("\n");
    current = current->next;
  }
}

// Find an entry by date
Entry* find_entry_by_date(char *date) {
  Node *current = head;
  while (current != NULL) {
    if (strcmp(current->entry.date, date) == 0) {
      return &current->entry;
    }
    current = current->next;
  }
  return NULL;
}

// Delete an entry by date
void delete_entry_by_date(char *date) {
  Node *current, *previous;
  current = head;
  previous = NULL;
  while (current != NULL) {
    if (strcmp(current->entry.date, date) == 0) {
      if (previous == NULL) {
        head = current->next;
      } else {
        previous->next = current->next;
      }
      free(current);
      return;
    }
    previous = current;
    current = current->next;
  }
}

// Main program
int main() {
  // Add some entries to the diary
  add_entry(create_entry("2023-01-01", "New Year's Day", "I went to the park with my friends and had a picnic."));
  add_entry(create_entry("2023-01-02", "Work day", "I worked on a project for most of the day."));
  add_entry(create_entry("2023-01-03", "Movie night", "I went to the movies with my girlfriend and saw a really good movie."));

  // Print all entries
  print_entries();

  // Find an entry by date
  Entry *entry = find_entry_by_date("2023-01-02");
  if (entry != NULL) {
    printf("Found entry:\n");
    printf("%s: %s\n", entry->date, entry->title);
    printf("%s\n", entry->body);
  } else {
    printf("No entry found for that date.\n");
  }

  // Delete an entry by date
  delete_entry_by_date("2023-01-01");

  // Print all entries again
  print_entries();

  return 0;
}