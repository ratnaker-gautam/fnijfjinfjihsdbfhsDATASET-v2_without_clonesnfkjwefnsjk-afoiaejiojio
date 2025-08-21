//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char **data;
  int num_rows;
  int num_cols;
} csv_t;

csv_t *csv_read(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  char line[1024];
  int num_rows = 0;
  int num_cols = 0;

  while (fgets(line, sizeof(line), fp)) {
    num_rows++;
    char *p = line;
    while (*p != '\0') {
      if (*p == ',') {
        num_cols++;
      }
      p++;
    }
  }

  csv_t *csv = malloc(sizeof(csv_t));
  csv->data = malloc(sizeof(char *) * num_rows);
  for (int i = 0; i < num_rows; i++) {
    csv->data[i] = malloc(sizeof(char) * num_cols);
  }

  rewind(fp);
  int row = 0;
  int col = 0;
  while (fgets(line, sizeof(line), fp)) {
    char *p = line;
    while (*p != '\0') {
      if (*p == ',') {
        csv->data[row][col] = '\0';
        col++;
      } else {
        csv->data[row][col] = *p;
      }
      p++;
    }
    csv->data[row][col] = '\0';
    col = 0;
    row++;
  }

  csv->num_rows = num_rows;
  csv->num_cols = num_cols;

  fclose(fp);

  return csv;
}

void csv_free(csv_t *csv) {
  for (int i = 0; i < csv->num_rows; i++) {
    free(csv->data[i]);
  }
  free(csv->data);
  free(csv);
}

int main() {
  csv_t *csv = csv_read("data.csv");
  if (csv == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  for (int i = 0; i < csv->num_rows; i++) {
    for (int j = 0; j < csv->num_cols; j++) {
      printf("%s ", csv->data[i][j]);
    }
    printf("\n");
  }

  csv_free(csv);

  return 0;
}