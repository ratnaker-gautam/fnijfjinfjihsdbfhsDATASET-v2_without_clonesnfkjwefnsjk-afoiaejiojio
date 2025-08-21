//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: portable
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

typedef struct Node {
  int data;
  struct Node* next;
} Node;

Node* insertAtTail(Node* head, int data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    head->next = newNode;
  }

  return head;
}

void printList(Node* head) {
  Node* current = head;
  while (current) {
    printf("%d ", current->data);
    current = current->next;
  }
  printf("\n");
}

int main() {
  srand(time(NULL));
  Node* head = NULL;

  // Insert some random numbers into the linked list
  for (int i = 0; i < MAX_NUM; i++) {
    insertAtTail(head, rand() % 10);
  }

  // Print the linked list
  printList(head);

  // Reverse the linked list
  reverseList(head);

  // Print the reversed linked list
  printList(head);

  return 0;
}

void reverseList(Node* head) {
  Node* prev = NULL;
  Node* current = head;
  Node* next = NULL;

  while (current) {
    next = current->next;
    current->next = prev;
    prev = current;
    current = next;
  }

  head = prev;
}