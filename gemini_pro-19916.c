//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define STACK_SIZE 100

typedef struct {
  int size;
  int *stack;
} stack;

stack *create_stack() {
  stack *s = malloc(sizeof(stack));
  if (!s) {
    perror("Failed to allocate memory for stack");
    exit(1);
  }
  s->size = 0;
  s->stack = malloc(sizeof(int) * STACK_SIZE);
  if (!s->stack) {
    perror("Failed to allocate memory for stack stack");
    exit(1);
  }
  return s;
}

void push(stack *s, int value) {
  if (s->size >= STACK_SIZE) {
    perror("Stack is full");
    exit(1);
  }
  s->stack[s->size++] = value;
}

int pop(stack *s) {
  if (s->size == 0) {
    perror("Stack is empty");
    exit(1);
  }
  return s->stack[--s->size];
}

int main(int argc, char **argv) {
  int num_disks;
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <num_disks>\n", argv[0]);
    exit(1);
  }
  num_disks = atoi(argv[1]);

  stack *towers[3];
  for (int i = 0; i < 3; i++) {
    towers[i] = create_stack();
  }

  // Push the disks onto the first tower.
  for (int i = num_disks; i > 0; i--) {
    push(towers[0], i);
  }

  // Solve the Tower of Hanoi problem.
  hanoi(num_disks, towers[0], towers[1], towers[2]);

  // Print the result.
  for (int i = 0; i < 3; i++) {
    while (towers[i]->size > 0) {
      printf("%d ", pop(towers[i]));
    }
    printf("\n");
  }

  // Free the memory used by the stacks.
  for (int i = 0; i < 3; i++) {
    free(towers[i]->stack);
    free(towers[i]);
  }

  return 0;
}

void hanoi(int num_disks, stack *source, stack *destination, stack *auxiliary) {
  if (num_disks == 1) {
    push(destination, pop(source));
    return;
  }

  hanoi(num_disks - 1, source, auxiliary, destination);
  push(destination, pop(source));
  hanoi(num_disks - 1, auxiliary, destination, source);
}