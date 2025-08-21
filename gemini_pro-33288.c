//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_RECORD_SIZE 100

// Define the database structure
typedef struct {
  char *name;
  char *value;
} Record;

// Define the database index structure
typedef struct {
  char *key;
  int *value;
} Index;

// Create a new database
void create_database(Record *records, int num_records, Index *indexes, int num_indexes) {
  // Create the records
  for (int i = 0; i < num_records; i++) {
    records[i].name = malloc(MAX_RECORD_SIZE);
    records[i].value = malloc(MAX_RECORD_SIZE);
    sprintf(records[i].name, "record%d", i);
    sprintf(records[i].value, "value%d", i);
  }

  // Create the indexes
  for (int i = 0; i < num_indexes; i++) {
    indexes[i].key = malloc(MAX_RECORD_SIZE);
    indexes[i].value = malloc(MAX_RECORDS * sizeof(int));
    sprintf(indexes[i].key, "index%d", i);
    for (int j = 0; j < num_records; j++) {
      indexes[i].value[j] = j;
    }
  }
}

// Print the database
void print_database(Record *records, int num_records, Index *indexes, int num_indexes) {
  // Print the records
  printf("Records:\n");
  for (int i = 0; i < num_records; i++) {
    printf("%s: %s\n", records[i].name, records[i].value);
  }

  // Print the indexes
  printf("Indexes:\n");
  for (int i = 0; i < num_indexes; i++) {
    printf("%s: ", indexes[i].key);
    for (int j = 0; j < num_records; j++) {
      printf("%d ", indexes[i].value[j]);
    }
    printf("\n");
  }
}

// Free the database
void free_database(Record *records, int num_records, Index *indexes, int num_indexes) {
  // Free the records
  for (int i = 0; i < num_records; i++) {
    free(records[i].name);
    free(records[i].value);
  }

  // Free the indexes
  for (int i = 0; i < num_indexes; i++) {
    free(indexes[i].key);
    free(indexes[i].value);
  }
}

int main() {
  // Create the database
  Record records[MAX_RECORDS];
  Index indexes[MAX_RECORDS];
  create_database(records, MAX_RECORDS, indexes, MAX_RECORDS);

  // Print the database
  print_database(records, MAX_RECORDS, indexes, MAX_RECORDS);

  // Free the database
  free_database(records, MAX_RECORDS, indexes, MAX_RECORDS);

  return 0;
}