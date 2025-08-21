//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int num_rows;
  int num_cols;
  char **data;
} csv_t;

csv_t *csv_read(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  csv_t *csv = malloc(sizeof(csv_t));
  if (csv == NULL) {
    fclose(fp);
    return NULL;
  }

  csv->num_rows = 0;
  csv->num_cols = 0;
  csv->data = NULL;

  char line[1024];
  while (fgets(line, sizeof(line), fp)) {
    csv->num_rows++;

    char *ptr = line;
    while (*ptr != '\0') {
      if (*ptr == ',') {
        csv->num_cols++;
      }
      ptr++;
    }
  }

  csv->data = malloc(sizeof(char *) * csv->num_rows);
  if (csv->data == NULL) {
    fclose(fp);
    free(csv);
    return NULL;
  }

  rewind(fp);

  int row = 0;
  while (fgets(line, sizeof(line), fp)) {
    char *ptr = line;
    int col = 0;
    while (*ptr != '\0') {
      if (*ptr == ',') {
        csv->data[row][col] = '\0';
        col++;
      } else {
        csv->data[row][col] = *ptr;
      }
      ptr++;
    }
    csv->data[row][col] = '\0';
    row++;
  }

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

int main(void) {
  csv_t *csv = csv_read("data.csv");
  if (csv == NULL) {
    return EXIT_FAILURE;
  }

  for (int i = 0; i < csv->num_rows; i++) {
    for (int j = 0; j < csv->num_cols; j++) {
      printf("%s ", csv->data[i][j]);
    }
    printf("\n");
  }

  csv_free(csv);

  return EXIT_SUCCESS;
}