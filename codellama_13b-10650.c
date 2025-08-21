//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: authentic
// unique_c_database_indexing_system.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 100
#define MAX_ENTRIES 1000

typedef struct {
  char key[MAX_KEY_LENGTH];
  char value[MAX_VALUE_LENGTH];
} entry_t;

typedef struct {
  entry_t entries[MAX_ENTRIES];
  int num_entries;
} database_t;

void init_database(database_t *db) {
  db->num_entries = 0;
}

void add_entry(database_t *db, char *key, char *value) {
  if (db->num_entries >= MAX_ENTRIES) {
    printf("Error: Database is full\n");
    return;
  }
  strcpy(db->entries[db->num_entries].key, key);
  strcpy(db->entries[db->num_entries].value, value);
  db->num_entries++;
}

char *get_value(database_t *db, char *key) {
  for (int i = 0; i < db->num_entries; i++) {
    if (strcmp(db->entries[i].key, key) == 0) {
      return db->entries[i].value;
    }
  }
  return NULL;
}

void delete_entry(database_t *db, char *key) {
  for (int i = 0; i < db->num_entries; i++) {
    if (strcmp(db->entries[i].key, key) == 0) {
      for (int j = i; j < db->num_entries - 1; j++) {
        db->entries[j] = db->entries[j + 1];
      }
      db->num_entries--;
      break;
    }
  }
}

int main() {
  database_t db;
  init_database(&db);

  add_entry(&db, "name", "John Doe");
  add_entry(&db, "age", "30");
  add_entry(&db, "city", "New York");
  add_entry(&db, "country", "USA");

  char *value = get_value(&db, "age");
  printf("Value for key 'age': %s\n", value);

  delete_entry(&db, "name");

  value = get_value(&db, "name");
  if (value == NULL) {
    printf("Entry for key 'name' does not exist\n");
  }

  return 0;
}