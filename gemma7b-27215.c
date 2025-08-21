//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: surrealist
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
  char** buffer;
  int bufferSize;
  int currentIndex;
} JsonParser;

JsonParser* parser_init(int size) {
  JsonParser* parser = malloc(sizeof(JsonParser));
  parser->head = NULL;
  parser->buffer = NULL;
  parser->bufferSize = size;
  parser->currentIndex = 0;

  return parser;
}

void parser_parse(JsonParser* parser, char* data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data[parser->currentIndex];
  newNode->next = parser->head;
  parser->head = newNode;

  parser->currentIndex++;
}

void parser_free(JsonParser* parser) {
  free(parser->buffer);
  free(parser->head);
  free(parser);
}

int main() {
  JsonParser* parser = parser_init(MAX_BUFFER_SIZE);
  parser_parse(parser, "\"Hello, world!\")");
  parser_parse(parser, ":{ \"name\": \"John Doe\", \"age\": 30 }");

  char* json_data = "";
  for (Node* node = parser->head; node; node = node->next) {
    json_data = realloc(json_data, (strlen(json_data) + 1) * sizeof(char));
    strcat(json_data, node->data);
  }

  printf("%s\n", json_data);

  parser_free(parser);

  return 0;
}