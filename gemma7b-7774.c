//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct JsonNode {
  char *key;
  struct JsonNode *next;
  union {
    int number;
    char *string;
  } data;
} JsonNode;

JsonNode *parseJson(char *jsonStr) {
  JsonNode *head = NULL;
  // Allocate memory for the root node
  JsonNode *newNode = malloc(sizeof(JsonNode));
  newNode->key = NULL;
  newNode->next = NULL;
  newNode->data.string = strdup(jsonStr);
  head = newNode;

  // Parse the remaining JSON string
  parseJsonRecursive(head, jsonStr + strlen(jsonStr), &head);

  return head;
}

void parseJsonRecursive(JsonNode *node, char *jsonStr, JsonNode **head) {
  // Check for commas and square brackets
  if (*jsonStr == ',' || *jsonStr == ']') {
    // Allocate memory for a new node
    JsonNode *newNode = malloc(sizeof(JsonNode));
    newNode->key = NULL;
    newNode->next = NULL;

    // If it's a comma, store the key-value pair
    if (*jsonStr == ',') {
      newNode->data.string = strdup(jsonStr + 1);
      node->next = newNode;
    }

    // If it's a square bracket, parse the array
    if (*jsonStr == ']') {
      newNode->data.string = strdup(jsonStr + 1);
      parseJsonRecursive(newNode, jsonStr + 2, head);
    }
  }

  // Move to the next character in the JSON string
  jsonStr++;

  // Recursively parse the remaining JSON string
  parseJsonRecursive(node, jsonStr, head);
}

int main() {
  char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
  JsonNode *head = parseJson(jsonStr);

  // Print the JSON data
  printf("Name: %s\n", head->data.string);
  printf("Age: %d\n", head->next->data.number);
  printf("Interests: ");
  for (JsonNode *node = head->next->next; node; node = node->next) {
    printf("%s, ", node->data.string);
  }
  printf("\n");

  return 0;
}