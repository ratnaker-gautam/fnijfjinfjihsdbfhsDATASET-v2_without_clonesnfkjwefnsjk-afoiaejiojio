//Gemma-7B DATASET v1.0 Category: Memory management ; Style: Linus Torvalds
#include <stdlib.h>
#include <unistd.h>

#define MAX_ALLOC 1024

typedef struct Node {
  struct Node* next;
  void* data;
} Node;

Node* head = NULL;

void* alloc(int size)
{
  if (size <= 0)
    return NULL;

  Node* newNode = malloc(sizeof(Node) + size);
  if (newNode == NULL)
    return NULL;

  newNode->next = head;
  head = newNode;
  newNode->data = (void*) ((char*) newNode + sizeof(Node));

  return newNode->data;
}

void free(void* ptr)
{
  Node* node = head;
  Node* prev = NULL;

  while (node)
  {
    if (node->data == ptr)
    {
      if (prev)
      {
        prev->next = node->next;
      }
      else
      {
        head = node->next;
      }
      free(node);
      return;
    }

    prev = node;
    node = node->next;
  }

  return;
}

int main()
{
  alloc(10);
  alloc(20);
  alloc(30);
  alloc(40);

  free(alloc(50));

  return 0;
}