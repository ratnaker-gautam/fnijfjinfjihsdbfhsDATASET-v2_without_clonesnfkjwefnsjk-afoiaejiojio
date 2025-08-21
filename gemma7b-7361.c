//Gemma-7B DATASET v1.0 Category: Cryptographic hash function ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define HASH_SIZE 1024
#define HASH_PRIME 3

#define PRIME_GENERATOR 11

typedef struct HashNode {
  char *data;
  struct HashNode *next;
} HashNode;

HashNode *hash_insert(HashNode *head, char *data) {
  int hash = hash_function(data);
  HashNode *node = malloc(sizeof(HashNode));
  node->data = strdup(data);
  node->next = NULL;

  if (head == NULL) {
    head = node;
  } else {
    node->next = hash_insert(head, data);
  }

  return head;
}

int hash_function(char *data) {
  int hash = 0;
  for (int i = 0; data[i] != '\0'; i++) {
    hash = (hash * HASH_PRIME) + data[i] * PRIME_GENERATOR;
  }

  return hash % HASH_SIZE;
}

int main() {
  HashNode *head = NULL;
  head = hash_insert(head, "abc");
  head = hash_insert(head, "def");
  head = hash_insert(head, "ghi");

  for (HashNode *node = head; node != NULL; node = node->next) {
    printf("%s ", node->data);
  }

  return 0;
}