//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define INDEX_SIZE 1000000

typedef struct {
  int key;
  int value;
} IndexEntry;

IndexEntry index[INDEX_SIZE];

int main() {
  int i, key, value;

  for (i = 0; i < INDEX_SIZE; i++) {
    index[i].key = -1;
    index[i].value = -1;
  }

  while (1) {
    printf("Enter key (0 to quit): ");
    scanf("%d", &key);

    if (key == 0) {
      break;
    }

    printf("Enter value: ");
    scanf("%d", &value);

    int indexOffset = key % INDEX_SIZE;

    while (index[indexOffset].key != -1) {
      indexOffset++;
      if (indexOffset == INDEX_SIZE) {
        indexOffset = 0;
      }
    }

    index[indexOffset].key = key;
    index[indexOffset].value = value;
  }

  while (1) {
    printf("Enter key to search for (0 to quit): ");
    scanf("%d", &key);

    if (key == 0) {
      break;
    }

    int indexOffset = key % INDEX_SIZE;

    while (index[indexOffset].key != -1) {
      if (index[indexOffset].key == key) {
        printf("Found value: %d\n", index[indexOffset].value);
        break;
      }

      indexOffset++;
      if (indexOffset == INDEX_SIZE) {
        indexOffset = 0;
      }
    }

    if (index[indexOffset].key == -1) {
      printf("Key not found\n");
    }
  }

  return 0;
}