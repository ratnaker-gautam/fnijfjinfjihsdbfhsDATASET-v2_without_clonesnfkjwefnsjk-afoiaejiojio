//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader {
  FILE *file;
  char **buffer;
  int bufferSize;
  int currentLine;
  int currentColumn;
} CSVReader;

CSVReader *csvReader_init(char *filename) {
  CSVReader *reader = malloc(sizeof(CSVReader));
  reader->file = fopen(filename, "r");
  reader->buffer = NULL;
  reader->bufferSize = 0;
  reader->currentLine = 0;
  reader->currentColumn = 0;
  return reader;
}

void csvReader_free(CSVReader *reader) {
  fclose(reader->file);
  free(reader->buffer);
  free(reader);
}

void csvReader_readNextLine(CSVReader *reader) {
  reader->currentLine++;
  char *line = fgets(reader->buffer, reader->bufferSize, reader->file);
  if (line) {
    reader->buffer = realloc(reader->buffer, (reader->bufferSize * 2) * sizeof(char *));
    reader->bufferSize *= 2;
    reader->buffer[reader->currentLine - 1] = line;
  }
}

void csvReader_readNextColumn(CSVReader *reader) {
  reader->currentColumn++;
  char **columns = reader->buffer[reader->currentLine - 1];
  columns[reader->currentColumn - 1] = malloc(MAX_BUFFER_SIZE);
  fgets(columns[reader->currentColumn - 1], MAX_BUFFER_SIZE, reader->file);
}

int main() {
  CSVReader *reader = csvReader_init("data.csv");
  csvReader_readNextLine(reader);
  csvReader_readNextColumn(reader);
  printf("%s", reader->buffer[0][0]);
  csvReader_free(reader);
  return 0;
}