//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: Linus Torvalds
// Linus Torvalds style C Database Indexing System

// Includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definitions
#define PAGE_SIZE 4096
#define INDEX_SIZE 1024
#define MAX_RECS 1000

// Data structures
typedef struct {
  int key;
  int page;
} IndexEntry;

typedef struct {
  int num_recs;
  int next_page;
  IndexEntry entries[INDEX_SIZE];
} IndexPage;

typedef struct {
  int num_pages;
  IndexPage pages[PAGE_SIZE];
} Index;

// Functions
Index* createIndex() {
  Index* index = malloc(sizeof(Index));
  index->num_pages = 0;
  return index;
}

void addRecord(Index* index, int key, int page) {
  // Find the appropriate page
  int page_index = index->num_pages - 1;
  while (page_index >= 0 && index->pages[page_index].num_recs == INDEX_SIZE) {
    page_index--;
  }

  // Add the record to the page
  IndexEntry* entry = &index->pages[page_index].entries[index->pages[page_index].num_recs];
  entry->key = key;
  entry->page = page;
  index->pages[page_index].num_recs++;

  // Split the page if necessary
  if (index->pages[page_index].num_recs == INDEX_SIZE) {
    // Create a new page
    IndexPage* new_page = malloc(sizeof(IndexPage));
    new_page->num_recs = 0;
    new_page->next_page = index->pages[page_index].next_page;
    index->pages[page_index].next_page = index->num_pages;
    index->pages[index->num_pages] = *new_page;
    index->num_pages++;

    // Move half of the entries to the new page
    int i;
    for (i = INDEX_SIZE / 2; i < INDEX_SIZE; i++) {
      new_page->entries[new_page->num_recs] = index->pages[page_index].entries[i];
      new_page->num_recs++;
      index->pages[page_index].entries[i].key = -1;
      index->pages[page_index].entries[i].page = -1;
      index->pages[page_index].num_recs--;
    }
  }

  // Update the index
  index->num_pages++;
}

int findRecord(Index* index, int key) {
  // Find the appropriate page
  int page_index = 0;
  while (page_index < index->num_pages && index->pages[page_index].entries[INDEX_SIZE - 1].key < key) {
    page_index++;
  }

  // Find the record on the page
  int i;
  for (i = 0; i < index->pages[page_index].num_recs; i++) {
    if (index->pages[page_index].entries[i].key == key) {
      return index->pages[page_index].entries[i].page;
    }
  }

  // Return -1 if the record was not found
  return -1;
}

// Main
int main() {
  // Create an index
  Index* index = createIndex();

  // Add some records to the index
  int i;
  for (i = 0; i < MAX_RECS; i++) {
    addRecord(index, i, i);
  }

  // Find a record
  int page = findRecord(index, 500);
  if (page != -1) {
    printf("Record found on page %d\n", page);
  } else {
    printf("Record not found\n");
  }

  // Free the index
  free(index);

  return 0;
}