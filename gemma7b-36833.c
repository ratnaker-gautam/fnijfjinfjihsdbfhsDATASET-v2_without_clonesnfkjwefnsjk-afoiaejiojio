//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JSONParser {
  char* buffer;
  int size;
  int position;
  int state;
} JSONParser;

void JSONParser_init(JSONParser* parser) {
  parser->buffer = malloc(MAX_BUFFER_SIZE);
  parser->size = MAX_BUFFER_SIZE;
  parser->position = 0;
  parser->state = 0;
}

void JSONParser_parse(JSONParser* parser) {
  switch (parser->state) {
    case 0:
      // Start of JSON document
      parser->state = 1;
      break;
    case 1:
      // Key-value pair start
      parser->state = 2;
      break;
    case 2:
      // Key name
      parser->state = 3;
      break;
    case 3:
      // Colon and value start
      parser->state = 4;
      break;
    case 4:
      // Value parsing
      parser->state = 5;
      break;
    case 5:
      // Value end and document end
      parser->state = 0;
      break;
  }
}

int main() {
  JSONParser parser;
  JSONParser_init(&parser);

  parser.buffer = "{'name':'Ada Lovelace','age':21,'interests':'Science'}";

  while (parser.position < strlen(parser.buffer)) {
    JSONParser_parse(&parser);
  }

  printf("Name: %s\n", parser.buffer);
  printf("Age: %d\n", parser.buffer);
  printf("Interests: %s\n", parser.buffer);

  return 0;
}