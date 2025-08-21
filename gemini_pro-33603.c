//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a database index entry
typedef struct IndexEntry {
  int key;
  long offset;
} IndexEntry;

// Define the structure of a database table
typedef struct Table {
  char *name;
  int num_rows;
  IndexEntry *index;
} Table;

// Create a new database table
Table *create_table(char *name) {
  Table *table = malloc(sizeof(Table));
  table->name = name;
  table->num_rows = 0;
  table->index = NULL;
  return table;
}

// Insert a new row into a database table
void insert_row(Table *table, int key, long offset) {
  // Create a new index entry
  IndexEntry *entry = malloc(sizeof(IndexEntry));
  entry->key = key;
  entry->offset = offset;

  // Insert the new index entry into the table's index
  table->index = realloc(table->index, (table->num_rows + 1) * sizeof(IndexEntry));
  table->index[table->num_rows] = *entry;
  table->num_rows++;
}

// Search for a row in a database table using a key
long search_row(Table *table, int key) {
  // Perform a binary search on the table's index
  int low = 0;
  int high = table->num_rows - 1;
  while (low <= high) {
    int mid = (low + high) / 2;
    if (table->index[mid].key == key) {
      return table->index[mid].offset;
    } else if (table->index[mid].key < key) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  // Return -1 if the key was not found
  return -1;
}

// Print the contents of a database table
void print_table(Table *table) {
  printf("Table: %s\n", table->name);
  printf("Number of rows: %d\n", table->num_rows);
  printf("Index:\n");
  for (int i = 0; i < table->num_rows; i++) {
    printf("%d: %ld\n", table->index[i].key, table->index[i].offset);
  }
}

// Free the memory allocated for a database table
void free_table(Table *table) {
  free(table->name);
  free(table->index);
  free(table);
}

// Main function
int main() {
  // Create a new database table
  Table *table = create_table("test_table");

  // Insert some rows into the table
  insert_row(table, 1, 10);
  insert_row(table, 2, 20);
  insert_row(table, 3, 30);
  insert_row(table, 4, 40);
  insert_row(table, 5, 50);

  // Print the contents of the table
  print_table(table);

  // Search for a row in the table using a key
  long offset = search_row(table, 3);
  printf("Offset of row with key 3: %ld\n", offset);

  // Free the memory allocated for the table
  free_table(table);

  return 0;
}