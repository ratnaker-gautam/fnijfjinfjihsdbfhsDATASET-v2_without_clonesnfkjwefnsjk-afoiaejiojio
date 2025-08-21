//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
  int x;
  int y;
  struct Node* next;
} Node;

void insert(Node** head, int x, int y) {
  Node* newNode = malloc(sizeof(Node));
  newNode->x = x;
  newNode->y = y;
  newNode->next = NULL;

  if (*head == NULL) {
    *head = newNode;
  } else {
    (*head)->next = newNode;
  }
}

void findPath(Node* head, int targetX, int targetY) {
  while (head) {
    if (head->x == targetX && head->y == targetY) {
      printf("Path found!\n");
      return;
    } else if (head->x > targetX || head->y > targetY) {
      return;
    } else {
      insert(head, head->x + 1, head->y);
      insert(head, head->x - 1, head->y);
      insert(head, head->x, head->y + 1);
      insert(head, head->x, head->y - 1);
    }
  }

  printf("Path not found.\n");
}

int main() {
  Node* head = NULL;
  insert(&head, 0, 0);
  insert(&head, 1, 0);
  insert(&head, 2, 0);
  insert(&head, 3, 0);
  insert(&head, 0, 1);
  insert(&head, 1, 1);
  insert(&head, 2, 1);
  insert(&head, 3, 1);

  findPath(head, 2, 1);

  return 0;
}