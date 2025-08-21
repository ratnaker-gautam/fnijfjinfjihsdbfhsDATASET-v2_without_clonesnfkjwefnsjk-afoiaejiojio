//Code Llama-13B DATASET v1.0 Category: Building a JSON Parser ; Style: multiplayer
/*
 * JSON Parser in a multiplayer style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
  char* key;
  char* value;
} KeyValuePair;

KeyValuePair* parse_json(char* json) {
  KeyValuePair* pairs = malloc(sizeof(KeyValuePair) * 10);
  char* key = NULL;
  char* value = NULL;
  int i = 0;

  while (*json) {
    if (*json == '{') {
      // Ignore
    } else if (*json == '}') {
      break;
    } else if (*json == '"') {
      key = malloc(BUFFER_SIZE);
      json++;
      while (*json && *json != '"') {
        key[i++] = *json;
        json++;
      }
      key[i] = '\0';
    } else if (*json == ':') {
      value = malloc(BUFFER_SIZE);
      json++;
      while (*json && *json != ',' && *json != '}') {
        value[i++] = *json;
        json++;
      }
      value[i] = '\0';
      pairs[i].key = key;
      pairs[i].value = value;
      i++;
    } else if (*json == ',') {
      // Ignore
    } else {
      printf("Invalid JSON syntax\n");
      return NULL;
    }
  }

  return pairs;
}

int main() {
  char* json = "{\"key1\":\"value1\",\"key2\":\"value2\"}";
  KeyValuePair* pairs = parse_json(json);
  for (int i = 0; i < 10; i++) {
    printf("%s: %s\n", pairs[i].key, pairs[i].value);
  }
  return 0;
}