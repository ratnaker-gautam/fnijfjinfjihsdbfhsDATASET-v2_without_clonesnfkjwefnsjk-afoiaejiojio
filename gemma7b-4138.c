//Gemma-7B DATASET v1.0 Category: Memory management ; Style: Linus Torvalds
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_ALLOC 1024

typedef struct MemBlock {
  struct MemBlock* next;
  char data[MAX_ALLOC];
} MemBlock;

MemBlock* head = NULL;

void* alloc(int size)
{
  MemBlock* newBlock = NULL;
  if (head == NULL)
  {
    head = (MemBlock*)malloc(sizeof(MemBlock));
    head->next = NULL;
  }

  for (newBlock = head; newBlock->next != NULL; newBlock = newBlock->next)
  {
    if (newBlock->data[0] == '\0')
    {
      newBlock->data[0] = size;
      return newBlock->data;
    }
  }

  newBlock = (MemBlock*)malloc(sizeof(MemBlock));
  newBlock->next = head;
  head = newBlock;
  newBlock->data[0] = size;
  return newBlock->data;
}

void free(void* ptr)
{
  MemBlock* currentBlock = head;
  MemBlock* previousBlock = NULL;

  for (currentBlock = head; currentBlock->next != NULL; currentBlock = currentBlock->next)
  {
    if (currentBlock->data == ptr)
    {
      if (previousBlock)
      {
        previousBlock->next = currentBlock->next;
      }
      else
      {
        head = currentBlock->next;
      }
      free(currentBlock);
      return;
    }
    previousBlock = currentBlock;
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
  free(alloc(60));
  return 0;
}