//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char *data;
  struct Node *next;
} Node;

typedef struct JSONParser {
  Node *root;
  int current_position;
  char buffer[MAX_BUFFER_SIZE];
  char **keys;
  int key_count;
} JSONParser;

JSONParser *parser_init(void) {
  JSONParser *parser = malloc(sizeof(JSONParser));
  parser->root = NULL;
  parser->current_position = 0;
  parser->buffer[0] = '\0';
  parser->keys = NULL;
  parser->key_count = 0;
  return parser;
}

void parser_parse(JSONParser *parser, char *json_string) {
  parser->buffer[0] = '\0';
  strcpy(parser->buffer, json_string);
  parser->current_position = 0;
  parser->keys = NULL;
  parser->key_count = 0;

  while (parser->current_position < strlen(parser->buffer)) {
    switch (parser->buffer[parser->current_position]) {
      case ' ':
      case '\t':
      case '\n':
        break;
      case '"':
        parser_parse_string(parser);
        break;
      case ':':
        parser_parse_key(parser);
        break;
      case ',':
        parser_parse_comma(parser);
        break;
      default:
        parser_parse_other(parser);
    }
  }
}

void parser_parse_string(JSONParser *parser) {
  char *string_start = parser->buffer + parser->current_position;
  parser->current_position += strlen(string_start) + 1;
  Node *node = malloc(sizeof(Node));
  node->data = strdup(string_start);
  node->next = parser->root;
  parser->root = node;
}

void parser_parse_key(JSONParser *parser) {
  char *key_start = parser->buffer + parser->current_position;
  parser->current_position += strlen(key_start) + 1;
  parser->keys = realloc(parser->keys, (parser->key_count + 1) * sizeof(char *));
  parser->keys[parser->key_count++] = strdup(key_start);
}

void parser_parse_comma(JSONParser *parser) {
  parser->current_position++;
}

void parser_parse_other(JSONParser *parser) {
  parser->current_position++;
}

int main(void) {
  JSONParser *parser = parser_init();
  parser_parse(parser, "{ 'name': 'John Doe', 'age': 30 }");
  printf("Keys: ");
  for (int i = 0; i < parser->key_count; i++) {
    printf("%s, ", parser->keys[i]);
  }
  printf("\n");
  printf("Data: ");
  for (Node *node = parser->root; node; node = node->next) {
    printf("%s, ", node->data);
  }
  printf("\n");
  return 0;
}