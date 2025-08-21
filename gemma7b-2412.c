//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_INDEX_SIZE 100
#define MAX_DATA_SIZE 1000

typedef struct IndexNode {
  char key[MAX_INDEX_SIZE];
  struct IndexNode* next;
} IndexNode;

typedef struct DataNode {
  char data[MAX_DATA_SIZE];
  struct DataNode* next;
} DataNode;

IndexNode* insertIndexNode(IndexNode* head, char* key) {
  IndexNode* newNode = (IndexNode*)malloc(sizeof(IndexNode));
  strcpy(newNode->key, key);
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    IndexNode* traverse = head;
    while (traverse->next) {
      traverse = traverse->next;
    }
    traverse->next = newNode;
  }

  return head;
}

DataNode* insertDataNode(DataNode* head, char* data) {
  DataNode* newNode = (DataNode*)malloc(sizeof(DataNode));
  strcpy(newNode->data, data);
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    DataNode* traverse = head;
    while (traverse->next) {
      traverse = traverse->next;
    }
    traverse->next = newNode;
  }

  return head;
}

void searchIndex(IndexNode* head, char* key) {
  IndexNode* traverse = head;
  while (traverse) {
    if (strcmp(traverse->key, key) == 0) {
      printf("Data for key %s: ", key);
      searchData(traverse->next, key);
      break;
    }
    traverse = traverse->next;
  }

  printf("Key not found.\n");
}

void searchData(DataNode* head, char* key) {
  DataNode* traverse = head;
  while (traverse) {
    if (strcmp(traverse->data, key) == 0) {
      printf("Data: %s\n", traverse->data);
      break;
    }
    traverse = traverse->next;
  }

  printf("Data not found.\n");
}

int main() {
  IndexNode* indexHead = NULL;
  DataNode* dataHead = NULL;

  insertIndexNode(indexHead, "John Doe");
  insertIndexNode(indexHead, "Jane Doe");
  insertIndexNode(indexHead, "Peter Pan");

  insertDataNode(dataHead, "John Doe's email address");
  insertDataNode(dataHead, "Jane Doe's phone number");
  insertDataNode(dataHead, "Peter Pan's address");

  searchIndex(indexHead, "Jane Doe");
  searchData(dataHead, "Jane Doe's phone number");

  return 0;
}