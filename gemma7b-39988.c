//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
  char *key;
  char *value;
  struct JsonNode *next;
} JsonNode;

JsonNode *parseJson(char *jsonStr) {
  JsonNode *head = NULL;
  JsonNode *tail = NULL;
  int i = 0;
  char buffer[MAX_BUFFER_SIZE];

  // Allocate memory for the JSON parser
  head = (JsonNode *)malloc(sizeof(JsonNode));
  tail = head;

  // Copy the JSON string into the buffer
  strcpy(buffer, jsonStr);

  // Iterate over the JSON string
  for (i = 0; buffer[i] != '\0'; i++) {
    // Check if the current character is a key-value separator (:)
    if (buffer[i] == ':') {
      // Allocate memory for the key and value
      tail->key = (char *)malloc(MAX_BUFFER_SIZE);
      tail->value = (char *)malloc(MAX_BUFFER_SIZE);

      // Get the key and value from the buffer
      int keyLen = 0;
      for (int j = i + 1; buffer[j] != ',' && buffer[j] != '}' && buffer[j] != '\0'; j++) {
        tail->key[keyLen++] = buffer[j];
      }
      tail->key[keyLen] = '\0';

      int valueLen = 0;
      for (int j = keyLen + 1; buffer[j] != ',' && buffer[j] != '}' && buffer[j] != '\0'; j++) {
        tail->value[valueLen++] = buffer[j];
      }
      tail->value[valueLen] = '\0';

      // Move to the next node
      tail = tail->next = (JsonNode *)malloc(sizeof(JsonNode));
    }
  }

  // Return the head of the JSON parser
  return head;
}

int main() {
  char jsonStr[] = "{ 'name': 'John Doe', 'age': 30 }";
  JsonNode *head = parseJson(jsonStr);

  // Print the JSON data
  for (JsonNode *node = head; node; node = node->next) {
    printf("%s: %s\n", node->key, node->value);
  }

  return 0;
}