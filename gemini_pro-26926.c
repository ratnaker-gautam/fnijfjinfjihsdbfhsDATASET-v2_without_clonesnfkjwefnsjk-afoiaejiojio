//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *key;
  char *value;
} json_pair;

typedef struct {
  json_pair *pairs;
  int num_pairs;
} json_object;

json_object *json_parse(char *json) {
  json_object *obj = malloc(sizeof(json_object));
  obj->pairs = NULL;
  obj->num_pairs = 0;

  char *start = json;
  char *end = json;
  while (*end != '\0') {
    if (*end == '{') {
      start = end + 1;
      end = strchr(start, '}');
      if (end == NULL) {
        fprintf(stderr, "Error: Unterminated JSON object\n");
        return NULL;
      }
      char *key = strndup(start, end - start);
      char *value = json_parse(end + 1);
      if (value == NULL) {
        fprintf(stderr, "Error: Could not parse JSON value\n");
        return NULL;
      }
      json_pair pair = {key, value};
      json_object_add_pair(obj, pair);
    } else if (*end == '[') {
      start = end + 1;
      end = strchr(start, ']');
      if (end == NULL) {
        fprintf(stderr, "Error: Unterminated JSON array\n");
        return NULL;
      }
      char *value = strndup(start, end - start);
      json_pair pair = {NULL, value};
      json_object_add_pair(obj, pair);
    } else if (*end == '"') {
      start = end + 1;
      end = strchr(start, '"');
      if (end == NULL) {
        fprintf(stderr, "Error: Unterminated JSON string\n");
        return NULL;
      }
      char *value = strndup(start, end - start);
      json_pair pair = {NULL, value};
      json_object_add_pair(obj, pair);
    } else if (*end == ':') {
      start = end + 1;
      end = strchr(start, ',');
      if (end == NULL) {
        end = strchr(start, '}');
        if (end == NULL) {
          fprintf(stderr, "Error: Unterminated JSON object\n");
          return NULL;
        }
      }
      char *key = strndup(start, end - start);
      json_pair pair = {key, NULL};
      json_object_add_pair(obj, pair);
    } else if (*end == ',') {
      start = end + 1;
      end = strchr(start, '}');
      if (end == NULL) {
        fprintf(stderr, "Error: Unterminated JSON object\n");
        return NULL;
      }
      char *key = strndup(start, end - start);
      json_pair pair = {key, NULL};
      json_object_add_pair(obj, pair);
    } else if (*end == '}') {
      return obj;
    }
    end++;
  }

  return obj;
}

void json_object_add_pair(json_object *obj, json_pair pair) {
  obj->pairs = realloc(obj->pairs, (obj->num_pairs + 1) * sizeof(json_pair));
  obj->pairs[obj->num_pairs] = pair;
  obj->num_pairs++;
}

void json_object_free(json_object *obj) {
  for (int i = 0; i < obj->num_pairs; i++) {
    free(obj->pairs[i].key);
    free(obj->pairs[i].value);
  }
  free(obj->pairs);
  free(obj);
}

int main() {
  char *json = "{\"name\": \"John Doe\", \"age\": 30, \"occupation\": \"Software Engineer\"}";
  json_object *obj = json_parse(json);
  if (obj == NULL) {
    fprintf(stderr, "Error: Could not parse JSON string\n");
    return 1;
  }
  for (int i = 0; i < obj->num_pairs; i++) {
    printf("%s: %s\n", obj->pairs[i].key, obj->pairs[i].value);
  }
  json_object_free(obj);
  return 0;
}