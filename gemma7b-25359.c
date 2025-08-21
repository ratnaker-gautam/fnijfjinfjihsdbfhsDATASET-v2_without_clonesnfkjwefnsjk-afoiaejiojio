//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define SUDO_SIZE 9

typedef struct SudokuCell {
  int num;
  struct SudokuCell* up;
  struct SudokuCell* down;
  struct SudokuCell* right;
  struct SudokuCell* left;
} SudokuCell;

void sudoku_init(SudokuCell** head) {
  *head = malloc(sizeof(SudokuCell));
  (*head)->num = 0;
  (*head)->up = NULL;
  (*head)->down = NULL;
  (*head)->right = NULL;
  (*head)->left = NULL;
}

void sudoku_insert(SudokuCell** head, int num) {
  SudokuCell* new_cell = malloc(sizeof(SudokuCell));
  new_cell->num = num;
  new_cell->up = NULL;
  new_cell->down = NULL;
  new_cell->right = NULL;
  new_cell->left = NULL;

  if (*head == NULL) {
    *head = new_cell;
  } else {
    (*head)->down = new_cell;
    *head = new_cell;
  }
}

void sudoku_solve(SudokuCell* head) {
  if (head->num != 0) {
    sudoku_solve(head->up);
    sudoku_solve(head->right);
    sudoku_solve(head->down);
  } else {
    for (int i = 1; i <= SUDO_SIZE; i++) {
      if (sudoku_is_valid(head, i) && sudoku_is_available(head, i)) {
        sudoku_insert(head, i);
        sudoku_solve(head);
        sudoku_delete(head, i);
      }
    }
  }
}

int sudoku_is_valid(SudokuCell* head, int num) {
  if (head == NULL) {
    return 1;
  } else if (head->num == num) {
    return 0;
  } else if (sudoku_is_valid(head->up, num) || sudoku_is_valid(head->right, num) || sudoku_is_valid(head->down, num)) {
    return 0;
  } else {
    return 1;
  }
}

int sudoku_is_available(SudokuCell* head, int num) {
  if (head == NULL) {
    return 1;
  } else if (head->num == num) {
    return 0;
  } else if (sudoku_is_available(head->up, num) || sudoku_is_available(head->right, num) || sudoku_is_available(head->down, num)) {
    return 0;
  } else {
    return 1;
  }
}

void sudoku_delete(SudokuCell* head, int num) {
  SudokuCell* prev = NULL;
  SudokuCell* current = head;

  while (current) {
    if (current->num == num) {
      if (prev) {
        prev->down = current->down;
      } else {
        head = current->down;
      }
      free(current);
      return;
    } else {
      prev = current;
      current = current->down;
    }
  }
}

int main() {
  SudokuCell* head = NULL;
  sudoku_init(&head);

  sudoku_insert(head, 5);
  sudoku_insert(head, 3);
  sudoku_insert(head, 0);
  sudoku_insert(head, 0);
  sudoku_insert(head, 0);
  sudoku_insert(head, 0);
  sudoku_insert(head, 0);
  sudoku_insert(head, 0);

  sudoku_solve(head);

  for (SudokuCell* current = head; current; current = current->down) {
    printf("%d ", current->num);
  }

  return 0;
}