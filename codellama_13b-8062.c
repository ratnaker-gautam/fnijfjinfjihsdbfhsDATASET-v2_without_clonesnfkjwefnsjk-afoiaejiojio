//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000

typedef struct {
  char key[MAX_KEY_SIZE];
  char value[MAX_VALUE_SIZE];
} KeyValuePair;

typedef struct {
  KeyValuePair* pairs;
  int numPairs;
} Index;

void addPair(Index* index, char* key, char* value) {
  KeyValuePair pair;
  strcpy(pair.key, key);
  strcpy(pair.value, value);
  index->pairs[index->numPairs++] = pair;
}

void deletePair(Index* index, char* key) {
  for (int i = 0; i < index->numPairs; i++) {
    if (strcmp(index->pairs[i].key, key) == 0) {
      for (int j = i; j < index->numPairs - 1; j++) {
        index->pairs[j] = index->pairs[j + 1];
      }
      index->numPairs--;
      break;
    }
  }
}

char* getValue(Index* index, char* key) {
  for (int i = 0; i < index->numPairs; i++) {
    if (strcmp(index->pairs[i].key, key) == 0) {
      return index->pairs[i].value;
    }
  }
  return NULL;
}

void printIndex(Index* index) {
  for (int i = 0; i < index->numPairs; i++) {
    printf("[%s] -> %s\n", index->pairs[i].key, index->pairs[i].value);
  }
}

int main() {
  Index index;
  index.numPairs = 0;
  index.pairs = malloc(sizeof(KeyValuePair) * 10);

  addPair(&index, "key1", "value1");
  addPair(&index, "key2", "value2");
  addPair(&index, "key3", "value3");

  deletePair(&index, "key2");

  char* value = getValue(&index, "key1");
  printf("Value for key1: %s\n", value);

  printIndex(&index);

  return 0;
}