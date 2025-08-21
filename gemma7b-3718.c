//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader {
  FILE* file;
  char** buffer;
  int bufferSize;
  int currentLine;
  int columns;
  char delimiter;
} CSVReader;

CSVReader* csvReader_init(char* filename, char delimiter) {
  CSVReader* reader = malloc(sizeof(CSVReader));

  reader->file = fopen(filename, "r");
  reader->buffer = NULL;
  reader->bufferSize = 0;
  reader->currentLine = 0;
  reader->columns = 0;
  reader->delimiter = delimiter;

  return reader;
}

void csvReader_readNextLine(CSVReader* reader) {
  reader->currentLine++;

  if (reader->bufferSize == 0) {
    reader->bufferSize = MAX_BUFFER_SIZE;
    reader->buffer = malloc(reader->bufferSize * sizeof(char*));
  }

  reader->buffer[reader->currentLine - 1] = fgets(reader->buffer, reader->bufferSize, reader->file);

  if (reader->buffer[reader->currentLine - 1] == NULL) {
    fclose(reader->file);
    free(reader->buffer);
    free(reader);
  }
}

int csvReader_getColumns(CSVReader* reader) {
  if (reader->columns == 0) {
    char* line = reader->buffer[reader->currentLine - 1];
    char* column = strchr(line, reader->delimiter);
    reader->columns = column ? column - line + 1 : 1;
  }

  return reader->columns;
}

char** csvReader_getRow(CSVReader* reader) {
  csvReader_readNextLine(reader);

  return reader->buffer[reader->currentLine - 1] ? reader->buffer[reader->currentLine - 1] : NULL;
}

int main() {
  CSVReader* reader = csvReader_init("example.csv", ',');

  char** row = csvReader_getRow(reader);
  int columns = csvReader_getColumns(reader);

  printf("Number of columns: %d\n", columns);

  for (int i = 0; row && i < columns; i++) {
    printf("Column %d: %s\n", i + 1, row[i]);
  }

  fclose(reader->file);
  free(reader->buffer);
  free(reader);

  return 0;
}