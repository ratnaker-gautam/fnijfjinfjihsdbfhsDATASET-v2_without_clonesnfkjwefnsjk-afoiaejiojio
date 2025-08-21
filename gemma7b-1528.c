//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_DATABASE_SIZE 1024

typedef struct Node {
  int data;
  struct Node* next;
} Node;

typedef struct Database {
  Node** buckets;
  int size;
  int capacity;
} Database;

Database* createDatabase(int capacity) {
  Database* db = malloc(sizeof(Database));
  db->buckets = NULL;
  db->size = 0;
  db->capacity = capacity;

  return db;
}

void insertIntoDatabase(Database* db, int data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (db->buckets == NULL) {
    db->buckets = malloc(sizeof(Node*) * db->capacity);
  }

  db->buckets[db->size++] = newNode;

  if (db->size >= db->capacity) {
    expandDatabase(db);
  }
}

void expandDatabase(Database* db) {
  int newCapacity = db->capacity * 2;
  Node** newBuckets = malloc(sizeof(Node*) * newCapacity);

  for (int i = 0; i < db->size; i++) {
    newBuckets[i] = db->buckets[i];
  }

  free(db->buckets);
  db->buckets = newBuckets;
  db->capacity = newCapacity;
}

int main() {
  Database* db = createDatabase(MAX_DATABASE_SIZE);

  insertIntoDatabase(db, 10);
  insertIntoDatabase(db, 20);
  insertIntoDatabase(db, 30);
  insertIntoDatabase(db, 40);
  insertIntoDatabase(db, 50);

  printf("Data in the database:");
  for (int i = 0; i < db->size; i++) {
    printf(" %d", db->buckets[i]->data);
  }

  return 0;
}