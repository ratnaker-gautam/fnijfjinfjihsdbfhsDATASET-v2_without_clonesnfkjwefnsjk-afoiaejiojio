//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 10
#define MAX_ROWS 1000

struct csv_reader {
  FILE *fp;
  char buffer[1024];
  int row, col;
  char *data[MAX_ROWS][MAX_COLUMNS];
};

struct csv_reader *csv_open(const char *filename) {
  struct csv_reader *reader = malloc(sizeof(struct csv_reader));
  if (!reader) {
    fprintf(stderr, "Error: unable to allocate memory for csv reader.\n");
    return NULL;
  }

  reader->fp = fopen(filename, "r");
  if (!reader->fp) {
    fprintf(stderr, "Error: unable to open file '%s'.\n", filename);
    free(reader);
    return NULL;
  }

  reader->row = 0;
  reader->col = 0;
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLUMNS; j++) {
      reader->data[i][j] = NULL;
    }
  }

  return reader;
}

int csv_close(struct csv_reader *reader) {
  if (reader->fp) {
    fclose(reader->fp);
  }
  for (int i = 0; i < MAX_ROWS; i++) {
    for (int j = 0; j < MAX_COLUMNS; j++) {
      if (reader->data[i][j]) {
        free(reader->data[i][j]);
      }
    }
  }
  free(reader);
  return 0;
}

int csv_next_row(struct csv_reader *reader) {
  if (!reader->fp) {
    return -1;
  }

  char *line = fgets(reader->buffer, sizeof(reader->buffer), reader->fp);
  if (!line) {
    return -1;
  }

  char *field = strtok(line, ",");
  while (field) {
    reader->data[reader->row][reader->col] = strdup(field);
    reader->col++;
    field = strtok(NULL, ",");
  }

  reader->row++;
  reader->col = 0;

  return 0;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  struct csv_reader *reader = csv_open(argv[1]);
  if (!reader) {
    return 1;
  }

  while (csv_next_row(reader) == 0) {
    for (int i = 0; i < reader->col; i++) {
      printf("%s\t", reader->data[reader->row][i]);
    }
    printf("\n");
  }

  csv_close(reader);

  return 0;
}