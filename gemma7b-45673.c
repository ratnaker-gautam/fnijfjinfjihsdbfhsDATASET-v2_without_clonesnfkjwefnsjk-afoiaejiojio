//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
  char *key;
  char *value;
  struct JsonNode *next;
} JsonNode;

struct JsonNode *parseJson(char *jsonString) {
  struct JsonNode *head = NULL;
  struct JsonNode *tail = NULL;
  char *jsonStringPtr = jsonString;

  while (*jsonStringPtr) {
    switch (*jsonStringPtr) {
      case '"':
        parseQuotedValue(head, tail, jsonStringPtr);
        break;
      case ':':
        parseKey(head, tail, jsonStringPtr);
        break;
      case ',':
        parseComma(head, tail, jsonStringPtr);
        break;
      default:
        jsonStringPtr++;
        break;
    }
  }

  return head;
}

void parseQuotedValue(struct JsonNode *head, struct JsonNode *tail, char *jsonStringPtr) {
  char *value = malloc(MAX_BUFFER_SIZE);
  int i = 0;

  for (; *jsonStringPtr && *jsonStringPtr != '"'; jsonStringPtr++) {
    value[i] = *jsonStringPtr;
    i++;
  }

  value[i] = '\0';

  tail = malloc(sizeof(struct JsonNode));
  tail->key = NULL;
  tail->value = value;
  tail->next = NULL;

  if (head) {
    head->next = tail;
  } else {
    head = tail;
  }
}

void parseKey(struct JsonNode *head, struct JsonNode *tail, char *jsonStringPtr) {
  char *key = malloc(MAX_BUFFER_SIZE);
  int i = 0;

  for (; *jsonStringPtr && *jsonStringPtr != ':'; jsonStringPtr++) {
    key[i] = *jsonStringPtr;
    i++;
  }

  key[i] = '\0';

  tail = malloc(sizeof(struct JsonNode));
  tail->key = key;
  tail->value = NULL;
  tail->next = NULL;

  if (head) {
    head->next = tail;
  } else {
    head = tail;
  }
}

void parseComma(struct JsonNode *head, struct JsonNode *tail, char *jsonStringPtr) {
  tail->next = malloc(sizeof(struct JsonNode));
  tail = tail->next;
  tail->key = NULL;
  tail->value = NULL;
  tail->next = NULL;
}

int main() {
  char jsonString[] = "{ 'name': 'John Doe', 'age': 30 }";
  struct JsonNode *head = parseJson(jsonString);

  while (head) {
    printf("%s: %s\n", head->key, head->value);
    head = head->next;
  }

  return 0;
}