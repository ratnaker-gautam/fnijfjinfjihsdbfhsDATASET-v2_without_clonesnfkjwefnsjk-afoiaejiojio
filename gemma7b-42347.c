//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonParser {
  char* buffer;
  int bufferSize;
  int position;
  struct JsonParser* nextParser;
} JsonParser;

JsonParser* parser_init(int size) {
  JsonParser* parser = malloc(sizeof(JsonParser));
  parser->buffer = malloc(size * MAX_BUFFER_SIZE);
  parser->bufferSize = size * MAX_BUFFER_SIZE;
  parser->position = 0;
  parser->nextParser = NULL;
  return parser;
}

void parser_append(JsonParser* parser, char data) {
  if (parser->position >= parser->bufferSize - 1) {
    parser->bufferSize *= 2;
    parser->buffer = realloc(parser->buffer, parser->bufferSize * MAX_BUFFER_SIZE);
  }
  parser->buffer[parser->position++] = data;
}

JsonParser* parser_parse(const char* jsonStr) {
  JsonParser* parser = parser_init(strlen(jsonStr) + 1);
  for (int i = 0; jsonStr[i] != '\0'; i++) {
    parser_append(parser, jsonStr[i]);
  }
  return parser;
}

void parser_free(JsonParser* parser) {
  free(parser->buffer);
  free(parser);
}

int main() {
  const char* jsonStr = "{ 'name': 'John Doe', 'age': 30 }";
  JsonParser* parser = parser_parse(jsonStr);
  printf("Name: %s, Age: %d", parser->buffer[12], parser->buffer[15]);
  parser_free(parser);
  return 0;
}