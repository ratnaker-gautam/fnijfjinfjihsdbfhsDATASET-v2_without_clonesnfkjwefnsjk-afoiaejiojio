//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader {
  FILE *file;
  char **buffer;
  int bufferSize;
  int currentLine;
  int **data;
  int dataSize;
} CSVReader;

CSVReader *csvReader_init(char *filename) {
  CSVReader *reader = malloc(sizeof(CSVReader));
  reader->file = fopen(filename, "r");
  reader->buffer = NULL;
  reader->bufferSize = 0;
  reader->currentLine = 0;
  reader->data = NULL;
  reader->dataSize = 0;

  return reader;
}

void csvReader_free(CSVReader *reader) {
  fclose(reader->file);
  free(reader->buffer);
  free(reader->data);
  free(reader);
}

int csvReader_readLine(CSVReader *reader) {
  char *line = NULL;
  int lineSize = 0;

  if (reader->currentLine == reader->dataSize) {
    reader->bufferSize *= 2;
    reader->buffer = realloc(reader->buffer, reader->bufferSize);
  }

  line = fgets(reader->buffer, reader->bufferSize, reader->file);

  if (line) {
    reader->currentLine++;
    return lineSize = strlen(line) + 1;
  } else {
    return 0;
  }
}

int csvReader_parseLine(CSVReader *reader, int lineSize) {
  char **data = NULL;
  int dataSize = 0;

  if (reader->dataSize == reader->currentLine) {
    reader->dataSize *= 2;
    reader->data = realloc(reader->data, reader->dataSize);
  }

  data = malloc(lineSize * sizeof(char *));

  for (int i = 0; i < lineSize; i++) {
    data[i] = strdup(fgets(NULL, MAX_BUFFER_SIZE, reader->file));
  }

  reader->data[reader->currentLine] = data;
  reader->currentLine++;

  return dataSize = lineSize;
}

int main() {
  CSVReader *reader = csvReader_init("data.csv");

  while (csvReader_readLine(reader) > 0) {
    csvReader_parseLine(reader, csvReader_readLine(reader));
  }

  csvReader_free(reader);

  return 0;
}