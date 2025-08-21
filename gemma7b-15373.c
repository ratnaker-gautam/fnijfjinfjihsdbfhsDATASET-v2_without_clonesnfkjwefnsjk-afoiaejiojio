//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 20

typedef struct CSV_Node {
  char **data;
  struct CSV_Node *next;
} CSV_Node;

CSV_Node *insert_node(CSV_Node *head, int rows, int cols) {
  CSV_Node *new_node = (CSV_Node *)malloc(sizeof(CSV_Node));
  new_node->data = (char **)malloc(rows * sizeof(char *));
  for (int r = 0; r < rows; r++) {
    new_node->data[r] = (char *)malloc(cols * sizeof(char));
  }

  new_node->next = head;
  return new_node;
}

void read_csv(CSV_Node *head, char *filename) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    return;
  }

  int rows = 0;
  char line[MAX_COLS];
  while (fgets(line, MAX_COLS, fp) != NULL) {
    rows++;
  }

  rewind(fp);

  insert_node(head, rows, MAX_COLS);

  int cols = 0;
  char **data = head->data[0];
  while (data[cols] != NULL) {
    cols++;
  }

  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
      fscanf(fp, "%s,", data[r][c]);
    }
  }

  fclose(fp);
}

int main() {
  CSV_Node *head = NULL;
  read_csv(head, "example.csv");

  return 0;
}