//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_COUNT 10

typedef struct csv_reader {
  FILE *fp;
  char *line;
  size_t line_length;
  char *fields[MAX_FIELD_COUNT];
  int field_count;
} csv_reader_t;

csv_reader_t *csv_reader_new(FILE *fp) {
  csv_reader_t *reader = malloc(sizeof(csv_reader_t));
  if (reader == NULL) {
    return NULL;
  }

  reader->fp = fp;
  reader->line = NULL;
  reader->line_length = 0;
  for (int i = 0; i < MAX_FIELD_COUNT; i++) {
    reader->fields[i] = NULL;
  }
  reader->field_count = 0;

  return reader;
}

void csv_reader_free(csv_reader_t *reader) {
  if (reader == NULL) {
    return;
  }

  if (reader->line != NULL) {
    free(reader->line);
  }

  for (int i = 0; i < MAX_FIELD_COUNT; i++) {
    if (reader->fields[i] != NULL) {
      free(reader->fields[i]);
    }
  }

  free(reader);
}

int csv_reader_next_line(csv_reader_t *reader) {
  if (reader == NULL) {
    return -1;
  }

  if (reader->line != NULL) {
    free(reader->line);
  }

  reader->line = NULL;
  reader->line_length = 0;
  reader->field_count = 0;

  char *line = NULL;
  size_t line_length = 0;
  ssize_t bytes_read = getline(&line, &line_length, reader->fp);
  if (bytes_read < 0) {
    return -1;
  }

  reader->line = line;
  reader->line_length = line_length;

  char *field = strtok(line, ",");
  while (field != NULL) {
    reader->fields[reader->field_count] = field;
    reader->field_count++;

    field = strtok(NULL, ",");
  }

  return reader->field_count;
}

int main() {
  FILE *fp = fopen("example.csv", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  csv_reader_t *reader = csv_reader_new(fp);
  if (reader == NULL) {
    perror("Error creating CSV reader");
    fclose(fp);
    return EXIT_FAILURE;
  }

  int line_count = 0;
  while (csv_reader_next_line(reader) > 0) {
    line_count++;

    printf("Line %d: ", line_count);
    for (int i = 0; i < reader->field_count; i++) {
      printf("%s ", reader->fields[i]);
    }
    printf("\n");
  }

  csv_reader_free(reader);
  fclose(fp);

  return EXIT_SUCCESS;
}