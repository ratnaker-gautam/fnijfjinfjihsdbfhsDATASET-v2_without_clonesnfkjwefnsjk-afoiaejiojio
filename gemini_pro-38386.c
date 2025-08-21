//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char **data;
  int rows;
  int cols;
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

  csv->data = NULL;
  csv->rows = 0;
  csv->cols = 0;

  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  while ((read = getline(&line, &len, fp)) != -1) {
    csv->rows++;

    char *data = strdup(line);
    if (data == NULL) {
      csv_free(csv);
      fclose(fp);
      free(line);
      return NULL;
    }

    int cols = 0;
    char *token = strtok(data, ",");
    while (token != NULL) {
      cols++;
      token = strtok(NULL, ",");
    }

    if (csv->cols == 0) {
      csv->cols = cols;
    } else if (csv->cols != cols) {
      csv_free(csv);
      fclose(fp);
      free(line);
      free(data);
      return NULL;
    }

    csv->data = realloc(csv->data, csv->rows * sizeof(char *));
    if (csv->data == NULL) {
      csv_free(csv);
      fclose(fp);
      free(line);
      free(data);
      return NULL;
    }

    csv->data[csv->rows - 1] = data;
  }

  fclose(fp);
  free(line);

  return csv;
}

void csv_free(csv_t *csv) {
  if (csv == NULL) {
    return;
  }

  for (int i = 0; i < csv->rows; i++) {
    free(csv->data[i]);
  }

  free(csv->data);
  free(csv);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  csv_t *csv = csv_read(argv[1]);
  if (csv == NULL) {
    printf("Error: Could not read CSV file.\n");
    return 1;
  }

  printf("CSV file loaded with %d rows and %d columns.\n", csv->rows, csv->cols);

  for (int i = 0; i < csv->rows; i++) {
    for (int j = 0; j < csv->cols; j++) {
      printf("%s", csv->data[i][j]);
      if (j < csv->cols - 1) {
        printf(",");
      }
    }
    printf("\n");
  }

  csv_free(csv);

  return 0;
}