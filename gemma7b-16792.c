//Gemma-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_HEIGHT 10

typedef struct Node {
  int data;
  struct Node* next;
} Node;

typedef struct Hanoi {
  Node* top;
} Hanoi;

Hanoi* hanoi_init(int height) {
  Hanoi* hanoi = malloc(sizeof(Hanoi));
  hanoi->top = NULL;

  for (int i = 0; i < height; i++) {
    Node* node = malloc(sizeof(Node));
    node->data = i + 1;
    node->next = hanoi->top;
    hanoi->top = node;
  }

  return hanoi;
}

void hanoi_solve(Hanoi* hanoi) {
  int height = hanoi->top->data;

  for (int i = height - 1; i >= 0; i--) {
    printf("Move disk %d from peg %d to peg %d.\n", hanoi->top->data, i + 1, height);
    hanoi_move(hanoi, i + 1, height);
  }
}

void hanoi_move(Hanoi* hanoi, int from, int to) {
  Node* node = hanoi->top;

  while (node->data != from) {
    node = node->next;
  }

  node->next = hanoi->top->next;
  hanoi->top = node;

  printf("Move disk %d from peg %d to peg %d.\n", node->data, from, to);
}

int main() {
  Hanoi* hanoi = hanoi_init(MAX_HEIGHT);
  hanoi_solve(hanoi);
  return 0;
}