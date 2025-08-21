//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_COUNT 1024
#define MAX_FIELDS_PER_RECORD 1024
#define DELIMITER ","

typedef struct {
  char *fields[MAX_FIELDS_PER_RECORD];
  int field_count;
} Record;

typedef struct {
  FILE *fp;
  char line[MAX_LINE_LENGTH];
  int line_number;
  Record record;
} CSVReader;

CSVReader *csv_reader_new(const char *filename) {
  CSVReader *reader = malloc(sizeof(CSVReader));
  if (!reader) {
    return NULL;
  }
  reader->fp = fopen(filename, "r");
  if (!reader->fp) {
    free(reader);
    return NULL;
  }
  reader->line_number = 0;
  reader->record.field_count = 0;
  return reader;
}

void csv_reader_free(CSVReader *reader) {
  if (!reader) {
    return;
  }
  fclose(reader->fp);
  free(reader);
}

int csv_reader_next_record(CSVReader *reader) {
  int c;
  int field_index = 0;
  reader->record.field_count = 0;
  while ((c = fgetc(reader->fp)) != EOF) {
    if (c == '\n') {
      reader->line_number++;
      break;
    } else if (c == DELIMITER) {
      reader->record.fields[field_index] = '\0';
      field_index++;
      reader->record.field_count++;
    } else {
      reader->record.fields[field_index] = c;
    }
  }
  return reader->record.field_count;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }
  CSVReader *reader = csv_reader_new(argv[1]);
  if (!reader) {
    fprintf(stderr, "Error: could not open file %s\n", argv[1]);
    return EXIT_FAILURE;
  }
  while (csv_reader_next_record(reader)) {
    for (int i = 0; i < reader->record.field_count; i++) {
      printf("%s", reader->record.fields[i]);
      if (i < reader->record.field_count - 1) {
        printf(",");
      }
    }
    printf("\n");
  }
  csv_reader_free(reader);
  return EXIT_SUCCESS;
}