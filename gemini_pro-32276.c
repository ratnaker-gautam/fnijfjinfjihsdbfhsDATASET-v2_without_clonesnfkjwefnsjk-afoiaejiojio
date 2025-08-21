//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a music library entry
typedef struct {
  char title[50];
  char artist[50];
  char album[50];
  int year;
} MusicEntry;

// Define the maximum number of entries in the library
#define MAX_ENTRIES 100

// Define the function to add an entry to the library
void add_entry(MusicEntry *library, int *num_entries, MusicEntry entry) {
  // Copy the entry into the library
  library[*num_entries] = entry;

  // Increment the number of entries in the library
  (*num_entries)++;
}

// Define the function to search for an entry in the library by title
MusicEntry *search_by_title(MusicEntry *library, int num_entries, char *title) {
  // Linear search for the entry
  for (int i = 0; i < num_entries; i++) {
    if (strcmp(library[i].title, title) == 0) {
      // Return the entry if found
      return &library[i];
    }
  }

  // Return NULL if not found
  return NULL;
}

// Define the function to print the library
void print_library(MusicEntry *library, int num_entries) {
  // Print the entries in the library
  for (int i = 0; i < num_entries; i++) {
    printf("%s - %s - %s - %d\n", library[i].title, library[i].artist, library[i].album, library[i].year);
  }
}

// Define the main function
int main(void) {
  // Create the music library
  MusicEntry library[MAX_ENTRIES];
  int num_entries = 0;

  // Add some entries to the library
  MusicEntry entry1 = {"Bohemian Rhapsody", "Queen", "A Night at the Opera", 1975};
  add_entry(library, &num_entries, entry1);

  MusicEntry entry2 = {"Stairway to Heaven", "Led Zeppelin", "Led Zeppelin IV", 1971};
  add_entry(library, &num_entries, entry2);

  MusicEntry entry3 = {"Hotel California", "Eagles", "Hotel California", 1976};
  add_entry(library, &num_entries, entry3);

  MusicEntry entry4 = {"Thriller", "Michael Jackson", "Thriller", 1982};
  add_entry(library, &num_entries, entry4);

  MusicEntry entry5 = {"Imagine", "John Lennon", "Imagine", 1971};
  add_entry(library, &num_entries, entry5);

  // Print the library
  print_library(library, num_entries);

  // Search for an entry in the library by title
  MusicEntry *result = search_by_title(library, num_entries, "Bohemian Rhapsody");

  // Print the result
  if (result != NULL) {
    printf("Found the entry: %s - %s - %s - %d\n", result->title, result->artist, result->album, result->year);
  } else {
    printf("Entry not found\n");
  }

  return 0;
}