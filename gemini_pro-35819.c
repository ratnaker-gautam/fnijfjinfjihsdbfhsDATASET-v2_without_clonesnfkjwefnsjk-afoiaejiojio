//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
  char **data;
  int num_rows;
  int num_cols;
} csv_data;

csv_data *read_csv(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  char line[MAX_LINE_LENGTH];
  int num_rows = 0;
  int num_cols = 0;
  while (fgets(line, MAX_LINE_LENGTH, fp)) {
    num_rows++;
    char *ptr = line;
    while (*ptr != '\0') {
      if (*ptr == ',') {
        num_cols++;
      }
      ptr++;
    }
  }

  fseek(fp, 0, SEEK_SET);

  csv_data *data = malloc(sizeof(csv_data));
  data->data = malloc(num_rows * num_cols * sizeof(char *));
  data->num_rows = num_rows;
  data->num_cols = num_cols;

  int row = 0;
  int col = 0;
  while (fgets(line, MAX_LINE_LENGTH, fp)) {
    char *ptr = line;
    while (*ptr != '\0') {
      if (*ptr == ',') {
        data->data[row * num_cols + col] = '\0';
        col++;
      } else {
        data->data[row * num_cols + col] = ptr;
      }
      ptr++;
    }
    data->data[row * num_cols + col] = '\0';
    row++;
    col = 0;
  }

  fclose(fp);

  return data;
}

void free_csv_data(csv_data *data) {
  free(data->data);
  free(data);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  csv_data *data = read_csv(argv[1]);
  if (data == NULL) {
    fprintf(stderr, "Error reading CSV file: %s\n", argv[1]);
    return 1;
  }

  for (int i = 0; i < data->num_rows; i++) {
    for (int j = 0; j < data->num_cols; j++) {
      printf("%s ", data->data[i * data->num_cols + j]);
    }
    printf("\n");
  }

  free_csv_data(data);

  return 0;
}