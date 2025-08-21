//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON_LENGTH 1024

typedef struct {
  char *key;
  char *value;
  struct json_object *next;
} json_object;

json_object *parse_json(char *json) {
  json_object *root_object = NULL;
  json_object *current_object = NULL;
  char *key = NULL;
  char *value = NULL;
  int in_string = 0;
  int in_key = 0;
  int in_value = 0;
  int in_array = 0;
  int array_index = 0;
  int escape_next = 0;
  int i;

  for (i = 0; i < strlen(json); i++) {
    char c = json[i];

    if (escape_next) {
      escape_next = 0;
      continue;
    }

    if (c == '\\') {
      escape_next = 1;
      continue;
    }

    if (in_string) {
      if (c == '"') {
        in_string = 0;
        if (in_key) {
          key[strlen(key)] = '\0';
          in_key = 0;
        } else if (in_value) {
          value[strlen(value)] = '\0';
          in_value = 0;
        }
      } else {
        if (in_key) {
          key = realloc(key, strlen(key) + 2);
          key[strlen(key)] = c;
          key[strlen(key) + 1] = '\0';
        } else if (in_value) {
          value = realloc(value, strlen(value) + 2);
          value[strlen(value)] = c;
          value[strlen(value) + 1] = '\0';
        }
      }
      continue;
    }

    if (c == '"') {
      in_string = 1;
      if (!in_key && !in_value) {
        key = malloc(1);
        *key = '\0';
        in_key = 1;
      } else if (in_key && !in_value) {
        value = malloc(1);
        *value = '\0';
        in_value = 1;
      }
      continue;
    }

    if (c == '{' || c == '[') {
      if (c == '[') {
        in_array = 1;
        array_index = 0;
      }

      if (root_object == NULL) {
        root_object = malloc(sizeof(json_object));
        root_object->key = NULL;
        root_object->value = NULL;
        root_object->next = NULL;
        current_object = root_object;
      } else {
        current_object->next = malloc(sizeof(json_object));
        current_object = current_object->next;
        current_object->key = NULL;
        current_object->value = NULL;
        current_object->next = NULL;
      }

      if (in_array) {
        current_object->key = malloc(10);
        sprintf(current_object->key, "%d", array_index);
        array_index++;
      }

      continue;
    }

    if (c == '}' || c == ']') {
      if (c == ']') {
        in_array = 0;
      }

      current_object = current_object->next;

      continue;
    }

    if (c == ':') {
      if (in_key && !in_value) {
        in_key = 0;
        in_value = 1;
      }

      continue;
    }

    if (c == ',') {
      if (!in_key && !in_value) {
        current_object = current_object->next;
      }

      continue;
    }

    if (!in_string) {
      if (!in_key && !in_value) {
        key = malloc(1);
        *key = '\0';
        in_key = 1;
      } else if (in_key && !in_value) {
        key = realloc(key, strlen(key) + 2);
        key[strlen(key)] = c;
        key[strlen(key) + 1] = '\0';
      } else if (in_key && in_value) {
        value = realloc(value, strlen(value) + 2);
        value[strlen(value)] = c;
        value[strlen(value) + 1] = '\0';
      }
    }
  }

  return root_object;
}

void print_json(json_object *object) {
  if (object == NULL) {
    return;
  }

  if (object->key != NULL) {
    printf("%s: ", object->key);
  }

  if (object->value != NULL) {
    printf("%s", object->value);
  }

  if (object->next != NULL) {
    printf(", ");
    print_json(object->next);
  }
}

int main() {
  char json[MAX_JSON_LENGTH];
  json_object *object;

  printf("Enter JSON: ");
  fgets(json, MAX_JSON_LENGTH, stdin);

  object = parse_json(json);

  printf("Parsed JSON: ");
  print_json(object);
  printf("\n");

  return 0;
}