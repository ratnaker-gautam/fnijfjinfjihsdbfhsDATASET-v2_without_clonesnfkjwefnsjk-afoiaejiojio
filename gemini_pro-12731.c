//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
  char *date;
  char *entry;
} diary_entry;

diary_entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *date, char *entry) {
  if (num_entries == MAX_ENTRIES) {
    fprintf(stderr, "Diary is full!\n");
    return;
  }

  entries[num_entries].date = strdup(date);
  entries[num_entries].entry = strdup(entry);
  num_entries++;
}

void print_entry(int index) {
  if (index < 0 || index >= num_entries) {
    fprintf(stderr, "Invalid entry index!\n");
    return;
  }

  printf("%s\n\n%s\n\n", entries[index].date, entries[index].entry);
}

void print_all_entries() {
  for (int i = 0; i < num_entries; i++) {
    print_entry(i);
  }
}

void free_entry(int index) {
  if (index < 0 || index >= num_entries) {
    fprintf(stderr, "Invalid entry index!\n");
    return;
  }

  free(entries[index].date);
  free(entries[index].entry);
  entries[index].date = NULL;
  entries[index].entry = NULL;
}

void free_all_entries() {
  for (int i = 0; i < num_entries; i++) {
    free_entry(i);
  }
}

int main() {
  // Add some sample entries
  add_entry("2023-01-01", "New Year's Day!");
  add_entry("2023-01-02", "Had a great day with friends!");
  add_entry("2023-01-03", "Working on a new project at work.");

  // Print all entries
  print_all_entries();

  // Free all entries
  free_all_entries();

  return 0;
}