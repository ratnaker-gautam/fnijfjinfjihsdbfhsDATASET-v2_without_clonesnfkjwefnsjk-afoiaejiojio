//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

typedef struct {
  char *fields[MAX_NUM_FIELDS];
  int num_fields;
} CSVRow;

typedef struct {
  FILE *fp;
  char line[MAX_LINE_LENGTH];
} CSVReader;

CSVReader *CSVReader_new(const char *filename) {
  CSVReader *reader = malloc(sizeof(CSVReader));
  if (reader == NULL) {
    return NULL;
  }

  reader->fp = fopen(filename, "r");
  if (reader->fp == NULL) {
    free(reader);
    return NULL;
  }

  return reader;
}

void CSVReader_free(CSVReader *reader) {
  if (reader == NULL) {
    return;
  }

  fclose(reader->fp);
  free(reader);
}

CSVRow *CSVReader_next_row(CSVReader *reader) {
  if (reader == NULL) {
    return NULL;
  }

  if (fgets(reader->line, MAX_LINE_LENGTH, reader->fp) == NULL) {
    return NULL;
  }

  CSVRow *row = malloc(sizeof(CSVRow));
  if (row == NULL) {
    return NULL;
  }

  char *field = strtok(reader->line, ",");
  int num_fields = 0;
  while (field != NULL) {
    row->fields[num_fields] = strdup(field);
    if (row->fields[num_fields] == NULL) {
      for (int i = 0; i < num_fields; i++) {
        free(row->fields[i]);
      }
      free(row);
      return NULL;
    }
    num_fields++;
    field = strtok(NULL, ",");
  }

  row->num_fields = num_fields;

  return row;
}

void CSVRow_free(CSVRow *row) {
  if (row == NULL) {
    return;
  }

  for (int i = 0; i < row->num_fields; i++) {
    free(row->fields[i]);
  }
  free(row);
}

int main() {
  CSVReader *reader = CSVReader_new("data.csv");
  if (reader == NULL) {
    fprintf(stderr, "Error opening file\n");
    return EXIT_FAILURE;
  }

  CSVRow *row;
  while ((row = CSVReader_next_row(reader)) != NULL) {
    for (int i = 0; i < row->num_fields; i++) {
      printf("%s\t", row->fields[i]);
    }
    printf("\n");
    CSVRow_free(row);
  }

  CSVReader_free(reader);

  return EXIT_SUCCESS;
}