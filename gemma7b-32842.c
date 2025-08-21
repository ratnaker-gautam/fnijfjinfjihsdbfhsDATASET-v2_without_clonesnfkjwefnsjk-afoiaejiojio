//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
  char *key;
  struct JsonNode *next;
  union {
    int number;
    char *string;
  } data;
} JsonNode;

typedef struct JsonParser {
  JsonNode *head;
  char **buffer;
  int bufferSize;
  int currentIndex;
  int state;
} JsonParser;

void JsonParser_init(JsonParser *parser) {
  parser->head = NULL;
  parser->buffer = NULL;
  parser->bufferSize = MAX_BUFFER_SIZE;
  parser->currentIndex = 0;
  parser->state = 0;
}

void JsonParser_parse(JsonParser *parser, char ch) {
  switch (parser->state) {
    case 0:
      if (ch == '{') {
        parser->state = 1;
      } else if (ch == '"') {
        parser->state = 2;
      } else if (ch == 'n') {
        parser->state = 3;
      }
      break;
    case 1:
      if (ch == '}') {
        parser->state = 0;
      } else if (ch == '"') {
        parser->state = 4;
      } else {
        parser->head = JsonNode_insert(parser->head, ch);
      }
      break;
    case 2:
      if (ch == '"') {
        parser->state = 1;
      } else {
        parser->head = JsonNode_insert(parser->head, ch);
      }
      break;
    case 3:
      if (ch == '}') {
        parser->state = 0;
      } else {
        parser->head = JsonNode_insert(parser->head, ch);
      }
      break;
    case 4:
      if (ch == '"') {
        parser->state = 1;
      } else {
        parser->head = JsonNode_insert(parser->head, ch);
      }
      break;
  }
}

void JsonNode_insert(JsonNode *head, char ch) {
  JsonNode *newNode = malloc(sizeof(JsonNode));
  newNode->key = NULL;
  newNode->next = head;
  newNode->data.string = strdup(&ch);
  return newNode;
}

int main() {
  JsonParser parser;
  JsonParser_init(&parser);

  char jsonStr[] = "{ 'name': 'John Doe', 'age': 30 }";
  for (int i = 0; jsonStr[i] != '\0'; i++) {
    JsonParser_parse(&parser, jsonStr[i]);
  }

  JsonNode *currentNode = parser.head;
  while (currentNode) {
    printf("%s: %s\n", currentNode->key, currentNode->data.string);
    currentNode = currentNode->next;
  }

  return 0;
}