//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define STACK_SIZE 1000000

typedef struct stack_node {
  int data;
  struct stack_node *next;
} stack_node_t;

typedef struct stack {
  stack_node_t *top;
  uint32_t size;
} stack_t;

void push(stack_t *stack, int data) {
  stack_node_t *new_node = malloc(sizeof(stack_node_t));
  new_node->data = data;
  new_node->next = stack->top;
  stack->top = new_node;
  stack->size++;
}

int pop(stack_t *stack) {
  if (stack->size == 0) {
    return -1;
  }
  stack_node_t *old_top = stack->top;
  int data = old_top->data;
  stack->top = old_top->next;
  free(old_top);
  stack->size--;
  return data;
}

int main() {
  stack_t stack_a;
  stack_t stack_b;
  stack_t stack_c;
  stack_a.top = NULL;
  stack_a.size = 0;
  stack_b.top = NULL;
  stack_b.size = 0;
  stack_c.top = NULL;
  stack_c.size = 0;

  for (int i = 1; i <= 10; i++) {
    push(&stack_a, i);
  }

  hanoi(&stack_a, &stack_b, &stack_c, 10);

  while (stack_c.size > 0) {
    printf("%d\n", pop(&stack_c));
  }

  return 0;
}

void hanoi(stack_t *stack_a, stack_t *stack_b, stack_t *stack_c, int n) {
  if (n == 1) {
    push(stack_c, pop(stack_a));
    return;
  }

  hanoi(stack_a, stack_c, stack_b, n - 1);
  push(stack_c, pop(stack_a));
  hanoi(stack_b, stack_a, stack_c, n - 1);
}