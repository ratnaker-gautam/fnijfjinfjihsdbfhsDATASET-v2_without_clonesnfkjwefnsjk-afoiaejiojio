//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 20

typedef struct {
  char name[MAX_NAME_LEN];
  int age;
} entry;

entry entries[MAX_ENTRIES];

int main() {
  int i;
  for (i = 0; i < MAX_ENTRIES; i++) {
    printf("Enter name: ");
    scanf("%s", entries[i].name);
    printf("Enter age: ");
    scanf("%d", &entries[i].age);
  }

  // Create a hash table to store the entries
  int hash_table[MAX_ENTRIES];
  for (i = 0; i < MAX_ENTRIES; i++) {
    hash_table[i] = i;
  }

  // Hash function to map the name to an index in the hash table
  int hash_function(char* name) {
    int hash = 0;
    for (int i = 0; i < strlen(name); i++) {
      hash += name[i];
    }
    return hash % MAX_ENTRIES;
  }

  // Insert the entries into the hash table
  for (i = 0; i < MAX_ENTRIES; i++) {
    int hash = hash_function(entries[i].name);
    while (hash_table[hash] != -1) {
      hash = (hash + 1) % MAX_ENTRIES;
    }
    hash_table[hash] = i;
  }

  // Search for an entry by name
  char search_name[MAX_NAME_LEN];
  printf("Enter name to search: ");
  scanf("%s", search_name);
  int search_hash = hash_function(search_name);
  while (hash_table[search_hash] != -1) {
    if (strcmp(entries[hash_table[search_hash]].name, search_name) == 0) {
      printf("Found entry: %s %d\n", entries[hash_table[search_hash]].name, entries[hash_table[search_hash]].age);
      break;
    }
    search_hash = (search_hash + 1) % MAX_ENTRIES;
  }

  return 0;
}