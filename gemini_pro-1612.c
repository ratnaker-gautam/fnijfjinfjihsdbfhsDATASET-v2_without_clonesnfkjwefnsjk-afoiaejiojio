//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char **data;
  int num_rows;
  int num_cols;
} csv_t;

csv_t *csv_new(char *filename) {
  csv_t *csv = malloc(sizeof(csv_t));
  if (!csv) {
    return NULL;
  }

  FILE *fp = fopen(filename, "r");
  if (!fp) {
    free(csv);
    return NULL;
  }

  char line[1024];
  int num_rows = 0;
  while (fgets(line, sizeof(line), fp)) {
    num_rows++;
  }

  rewind(fp);

  csv->data = malloc(sizeof(char *) * num_rows);
  if (!csv->data) {
    fclose(fp);
    free(csv);
    return NULL;
  }

  int num_cols = 0;
  for (int i = 0; i < num_rows; i++) {
    fgets(line, sizeof(line), fp);
    char *data = strtok(line, ",");
    while (data) {
      num_cols++;
      data = strtok(NULL, ",");
    }
  }

  rewind(fp);

  for (int i = 0; i < num_rows; i++) {
    csv->data[i] = malloc(sizeof(char) * num_cols);
    if (!csv->data[i]) {
      for (int j = 0; j < i; j++) {
        free(csv->data[j]);
      }
      free(csv->data);
      fclose(fp);
      free(csv);
      return NULL;
    }

    fgets(line, sizeof(line), fp);
    char *data = strtok(line, ",");
    int j = 0;
    while (data) {
      strcpy(csv->data[i][j], data);
      j++;
      data = strtok(NULL, ",");
    }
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
  csv_t *csv = csv_new("data.csv");
  if (!csv) {
    printf("Error loading CSV file.\n");
    return 1;
  }

  for (int i = 0; i < csv->num_rows; i++) {
    for (int j = 0; j < csv->num_cols; j++) {
      printf("%s\t", csv->data[i][j]);
    }
    printf("\n");
  }

  csv_free(csv);

  return 0;
}