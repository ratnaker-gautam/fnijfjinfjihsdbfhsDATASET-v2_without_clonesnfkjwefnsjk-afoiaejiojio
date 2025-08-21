//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct Node {
  char data[MAX_BUFFER_SIZE];
  struct Node* next;
} Node;

typedef struct XMLParser {
  Node** head;
  char current_element[MAX_BUFFER_SIZE];
  int current_element_length;
  char buffer[MAX_BUFFER_SIZE];
  int buffer_position;
  int state;
} XMLParser;

void xml_parser_init(XMLParser* parser) {
  parser->head = NULL;
  parser->current_element[0] = '\0';
  parser->current_element_length = 0;
  parser->buffer[0] = '\0';
  parser->buffer_position = 0;
  parser->state = 0;
}

void xml_parser_parse(XMLParser* parser, char* data) {
  switch (parser->state) {
    case 0:
      if (data[0] == '<') {
        parser->state = 1;
      }
      break;
    case 1:
      if (data[0] == '>') {
        parser->state = 2;
        parser->current_element_length = parser->buffer_position - 1;
        parser->current_element[parser->current_element_length] = '\0';
      } else {
        parser->buffer[parser->buffer_position++] = data[0];
      }
      break;
    case 2:
      if (data[0] == '/') {
        parser->state = 0;
      } else {
        parser->buffer[parser->buffer_position++] = data[0];
      }
      break;
  }

  parser->buffer[parser->buffer_position] = '\0';
}

int main() {
  XMLParser parser;
  xml_parser_init(&parser);

  char* data = "<foo><bar>Hello, world!</bar></foo>";
  xml_parser_parse(&parser, data);

  printf("Current element: %s\n", parser.current_element);
  printf("Current element length: %d\n", parser.current_element_length);

  return 0;
}