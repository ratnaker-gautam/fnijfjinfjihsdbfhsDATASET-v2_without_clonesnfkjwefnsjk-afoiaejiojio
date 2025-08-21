//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TOKEN_LENGTH 1024

typedef enum {
  JSON_TYPE_NULL,
  JSON_TYPE_STRING,
  JSON_TYPE_NUMBER,
  JSON_TYPE_BOOL,
  JSON_TYPE_ARRAY,
  JSON_TYPE_OBJECT
} JSONType;

typedef struct {
  JSONType type;
  union {
    char *string;
    double number;
    bool boolean;
    struct {
      int size;
      void **elements;
    } array;
    struct {
      int size;
      char **keys;
      void **values;
    } object;
  } value;
} JSONValue;

typedef struct {
  char *text;
  int text_length;
  int index;
} JSONParser;

char *json_parser_get_token(JSONParser *parser) {
  int start = parser->index;
  while (parser->index < parser->text_length &&
         (parser->text[parser->index] != ' ' &&
          parser->text[parser->index] != '\n' &&
          parser->text[parser->index] != '\t' &&
          parser->text[parser->index] != '\r')) {
    parser->index++;
  }
  int end = parser->index;
  int length = end - start;
  char *token = malloc(length + 1);
  strncpy(token, parser->text + start, length);
  token[length] = '\0';
  return token;
}

JSONValue *json_parser_parse_value(JSONParser *parser) {
  char *token = json_parser_get_token(parser);
  JSONValue *value = malloc(sizeof(JSONValue));
  if (!strcmp(token, "null")) {
    value->type = JSON_TYPE_NULL;
  } else if (!strcmp(token, "true") || !strcmp(token, "false")) {
    value->type = JSON_TYPE_BOOL;
    value->value.boolean = !strcmp(token, "true");
  } else if (token[0] == '"') {
    value->type = JSON_TYPE_STRING;
    value->value.string = strdup(token + 1);
    value->value.string[strlen(value->value.string) - 1] = '\0';
  } else if (token[0] >= '0' && token[0] <= '9') {
    value->type = JSON_TYPE_NUMBER;
    value->value.number = atof(token);
  } else if (token[0] == '[') {
    value->type = JSON_TYPE_ARRAY;
    value->value.array.size = 0;
    value->value.array.elements = NULL;
    char *next_token = json_parser_get_token(parser);
    while (strcmp(next_token, "]")) {
      value->value.array.elements = realloc(value->value.array.elements,
                                           (value->value.array.size + 1) * sizeof(void *));
      value->value.array.elements[value->value.array.size] = json_parser_parse_value(parser);
      value->value.array.size++;
      next_token = json_parser_get_token(parser);
    }
  } else if (token[0] == '{') {
    value->type = JSON_TYPE_OBJECT;
    value->value.object.size = 0;
    value->value.object.keys = NULL;
    value->value.object.values = NULL;
    char *next_token = json_parser_get_token(parser);
    while (strcmp(next_token, "}")) {
      value->value.object.keys = realloc(value->value.object.keys,
                                        (value->value.object.size + 1) * sizeof(char *));
      value->value.object.keys[value->value.object.size] = json_parser_get_token(parser);
      value->value.object.values = realloc(value->value.object.values,
                                         (value->value.object.size + 1) * sizeof(void *));
      value->value.object.values[value->value.object.size] = json_parser_parse_value(parser);
      value->value.object.size++;
      next_token = json_parser_get_token(parser);
    }
  }
  free(token);
  return value;
}

JSONValue *json_parser_parse(char *text) {
  JSONParser parser;
  parser.text = text;
  parser.text_length = strlen(text);
  parser.index = 0;
  return json_parser_parse_value(&parser);
}

void json_value_print(JSONValue *value, int indent) {
  for (int i = 0; i < indent; i++) {
    printf("  ");
  }
  switch (value->type) {
    case JSON_TYPE_NULL:
      printf("null");
      break;
    case JSON_TYPE_STRING:
      printf("\"%s\"", value->value.string);
      break;
    case JSON_TYPE_NUMBER:
      printf("%lf", value->value.number);
      break;
    case JSON_TYPE_BOOL:
      printf("%s", value->value.boolean ? "true" : "false");
      break;
    case JSON_TYPE_ARRAY:
      printf("[");
      for (int i = 0; i < value->value.array.size; i++) {
        printf("\n");
        json_value_print(value->value.array.elements[i], indent + 1);
        if (i < value->value.array.size - 1) {
          printf(",");
        }
      }
      printf("\n");
      for (int i = 0; i < indent; i++) {
        printf("  ");
      }
      printf("]");
      break;
    case JSON_TYPE_OBJECT:
      printf("{");
      for (int i = 0; i < value->value.object.size; i++) {
        printf("\n");
        for (int j = 0; j < indent + 1; j++) {
          printf("  ");
        }
        printf("\"%s\": ", value->value.object.keys[i]);
        json_value_print(value->value.object.values[i], indent + 1);
        if (i < value->value.object.size - 1) {
          printf(",");
        }
      }
      printf("\n");
      for (int i = 0; i < indent; i++) {
        printf("  ");
      }
      printf("}");
      break;
  }
}

int main() {
  char *json_text = "{\"name\": \"John Doe\", \"age\": 30, \"occupation\": \"Software Engineer\", \"hobbies\": [\"Coding\", \"Reading\", \"Playing video games\"]}";
  JSONValue *json_value = json_parser_parse(json_text);
  json_value_print(json_value, 0);
  return 0;
}