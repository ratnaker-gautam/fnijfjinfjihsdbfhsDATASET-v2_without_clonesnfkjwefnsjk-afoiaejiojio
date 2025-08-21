//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _json {
  char *key;
  char *value;
} json;

int main() {
  char *json_string = "{\"key\":\"value\"}";
  json *json_object = malloc(sizeof(json));

  int i = 0;
  int j = 0;
  int key_start = 0;
  int key_end = 0;
  int value_start = 0;
  int value_end = 0;
  char *key;
  char *value;

  while (json_string[i] != '\0') {
    if (json_string[i] == '"') {
      if (j == 0) {
        key_start = i + 1;
      } else {
        key_end = i;
      }
      j++;
    } else if (json_string[i] == ':') {
      value_start = i + 1;
    } else if (json_string[i] == ',') {
      value_end = i;
    }
    i++;
  }

  key = malloc(key_end - key_start + 1);
  strncpy(key, json_string + key_start, key_end - key_start);
  key[key_end - key_start] = '\0';

  value = malloc(value_end - value_start + 1);
  strncpy(value, json_string + value_start, value_end - value_start);
  value[value_end - value_start] = '\0';

  json_object->key = key;
  json_object->value = value;

  printf("Key: %s\n", json_object->key);
  printf("Value: %s\n", json_object->value);

  free(json_object->key);
  free(json_object->value);
  free(json_object);

  return 0;
}