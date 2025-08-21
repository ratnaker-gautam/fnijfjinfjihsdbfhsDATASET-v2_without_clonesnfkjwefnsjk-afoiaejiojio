//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
  char *key;
  char *value;
  struct JsonNode *next;
} JsonNode;

JsonNode *parseJson(char *jsonString) {
  JsonNode *head = NULL;
  int index = 0;
  char buffer[MAX_BUFFER_SIZE];

  while (jsonString[index] != '\0') {
    // Extract key-value pair
    char *key = NULL;
    char *value = NULL;
    int keyLength = 0;
    int valueLength = 0;

    // Find key
    while (jsonString[index] != ':') {
      buffer[keyLength++] = jsonString[index];
      index++;
    }

    // Find value
    index++;
    while (jsonString[index] != ',' || jsonString[index] != '\0') {
      buffer[valueLength++] = jsonString[index];
      index++;
    }

    // Create JSON node
    JsonNode *newNode = malloc(sizeof(JsonNode));
    newNode->key = strdup(buffer);
    newNode->value = strdup(buffer + keyLength);
    newNode->next = head;
    head = newNode;
  }

  return head;
}

int main() {
  char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
  JsonNode *head = parseJson(jsonString);

  // Print JSON data
  for (JsonNode *node = head; node; node = node->next) {
    printf("%s: %s\n", node->key, node->value);
  }

  return 0;
}