//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char data;
  struct Node* next;
} Node;

typedef struct JsonParser {
  Node* head;
  int currentPosition;
  char buffer[MAX_BUFFER_SIZE];
  int bufferPosition;
} JsonParser;

JsonParser* parser_init() {
  JsonParser* parser = malloc(sizeof(JsonParser));
  parser->head = NULL;
  parser->currentPosition = 0;
  parser->bufferPosition = 0;
  return parser;
}

void parser_parse(JsonParser* parser, char* json) {
  parser->bufferPosition = 0;
  strcpy(parser->buffer, json);
  parser->currentPosition = 0;
  parser_parse_inner(parser);
}

void parser_parse_inner(JsonParser* parser) {
  char currentChar;
  Node* newNode;
  switch (currentChar = parser->buffer[parser->currentPosition]) {
    case '"':
      newNode = malloc(sizeof(Node));
      newNode->data = '"';
      newNode->next = parser->head;
      parser->head = newNode;
      parser->currentPosition++;
      parser_parse_inner(parser);
      break;
    case ' ':
    case ',':
    case ':':
    case ']':
    case '}':
      parser->currentPosition++;
      parser_parse_inner(parser);
      break;
    default:
      parser->currentPosition++;
      break;
  }
}

int main() {
  char json[] = "{ 'name': 'Claude Shannon', 'age': 100 }";
  JsonParser* parser = parser_init();
  parser_parse(parser, json);
  return 0;
}