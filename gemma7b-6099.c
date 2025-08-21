//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader {
  FILE* file;
  char** buffer;
  int lineNumber;
  int columns;
} CSVReader;

CSVReader* csvReader_init(char* filename, int columns) {
  CSVReader* reader = malloc(sizeof(CSVReader));
  reader->file = fopen(filename, "r");
  reader->buffer = NULL;
  reader->lineNumber = 0;
  reader->columns = columns;

  return reader;
}

void csvReader_readNextLine(CSVReader* reader) {
  reader->buffer = realloc(reader->buffer, MAX_BUFFER_SIZE * (reader->columns + 1));
  fgets(reader->buffer, MAX_BUFFER_SIZE, reader->file);
  reader->lineNumber++;
}

char** csvReader_getColumns(CSVReader* reader) {
  return reader->buffer;
}

void csvReader_free(CSVReader* reader) {
  fclose(reader->file);
  free(reader->buffer);
  free(reader);
}

int main() {
  CSVReader* reader = csvReader_init("data.csv", 3);
  csvReader_readNextLine(reader);
  char** columns = csvReader_getColumns(reader);

  for (int i = 0; columns[i] != NULL; i++) {
    printf("%s,", columns[i]);
  }

  printf("\n");

  csvReader_readNextLine(reader);
  columns = csvReader_getColumns(reader);

  for (int i = 0; columns[i] != NULL; i++) {
    printf("%s,", columns[i]);
  }

  printf("\n");

  csvReader_free(reader);

  return 0;
}