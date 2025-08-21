//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonParser {
  char **buffer;
  int capacity;
  int cursor;
  struct JsonParser *next;
} JsonParser;

JsonParser *parser_init(int capacity) {
  JsonParser *parser = malloc(sizeof(JsonParser));
  parser->buffer = malloc(sizeof(char *) * capacity);
  parser->capacity = capacity;
  parser->cursor = 0;
  parser->next = NULL;
  return parser;
}

void parser_free(JsonParser *parser) {
  free(parser->buffer);
  free(parser);
}

void parser_append(JsonParser *parser, char data) {
  if (parser->cursor >= parser->capacity - 1) {
    parser_expand(parser);
  }
  parser->buffer[parser->cursor++] = data;
}

void parser_expand(JsonParser *parser) {
  int new_capacity = parser->capacity * 2;
  parser->buffer = realloc(parser->buffer, sizeof(char *) * new_capacity);
  parser->capacity = new_capacity;
}

JsonParser *parser_parse(const char *json_string) {
  int length = strlen(json_string);
  JsonParser *parser = parser_init(length);
  for (int i = 0; i < length; i++) {
    parser_append(parser, json_string[i]);
  }
  parser_append(parser, '\0');
  return parser;
}

int main() {
  const char *json_string = "{ 'name': 'John Doe', 'age': 30 }";
  JsonParser *parser = parser_parse(json_string);
  printf("Name: %s\n", parser->buffer[0]);
  printf("Age: %d\n", parser->buffer[2]);
  parser_free(parser);
  return 0;
}