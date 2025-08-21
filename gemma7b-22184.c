//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 20

typedef struct CSV_Reader {
  FILE *fp;
  int rows;
  int cols;
  char **data;
} CSV_Reader;

CSV_Reader *csv_reader_init(char *filename) {
  CSV_Reader *reader = malloc(sizeof(CSV_Reader));
  reader->fp = fopen(filename, "r");
  reader->rows = 0;
  reader->cols = 0;
  reader->data = NULL;
  return reader;
}

void csv_reader_read_data(CSV_Reader *reader) {
  char line[MAX_ROWS][MAX_COLS];
  int i, j;
  reader->rows = 0;
  reader->cols = 0;
  while (fgets(line[reader->rows], MAX_COLS, reader->fp) != NULL) {
    reader->rows++;
    for (i = 0; line[reader->rows - 1][i] != '\0'; i++) {
      reader->cols++;
    }
  }
  reader->data = malloc(reader->rows * sizeof(char *) + reader->cols * sizeof(char));
  reader->data[0] = malloc(reader->rows * sizeof(char *) + reader->cols * sizeof(char));
  for (i = 0; i < reader->rows; i++) {
    reader->data[i] = malloc(reader->cols * sizeof(char));
  }
  rewind(reader->fp);
  reader->rows = 0;
  reader->cols = 0;
  while (fgets(line[reader->rows], MAX_COLS, reader->fp) != NULL) {
    for (i = 0; line[reader->rows][i] != '\0'; i++) {
      reader->data[reader->rows][i] = line[reader->rows][i];
    }
    reader->rows++;
  }
}

void csv_reader_free(CSV_Reader *reader) {
  free(reader->data);
  fclose(reader->fp);
  free(reader);
}

int main() {
  CSV_Reader *reader = csv_reader_init("test.csv");
  csv_reader_read_data(reader);
  csv_reader_free(reader);
  return 0;
}