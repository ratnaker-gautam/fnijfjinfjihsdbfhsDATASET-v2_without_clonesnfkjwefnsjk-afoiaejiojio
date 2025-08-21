//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define RED "\e[31m"
#define GREEN "\e[32m"
#define CYAN "\e[36m"
#define RESET "\e[0m"

typedef enum {
  VALUE_NULL,
  VALUE_BOOL,
  VALUE_NUMBER,
  VALUE_STRING,
  VALUE_ARRAY,
  VALUE_OBJECT
} ValueType;

typedef struct {
  ValueType type;
  union {
    bool bool_value;
    int number_value;
    char *string_value;
    int array_size;
    char **array_values;
    int object_size;
    char **object_keys;
    char **object_values;
  };
} Value;

typedef struct {
  int pos;
  int len;
  char *data;
} JSONParser;

Value *parse_json(JSONParser *parser) {
  char c;
  while (parser->pos < parser->len) {
    // Skip whitespace
    while ((c = parser->data[parser->pos]) == ' ' || c == '\t' || c == '\n' || c == '\r') {
      parser->pos++;
    }

    // Check for start of value
    switch (c) {
    case 'n':
      // Null value
      parser->pos += 4;
      return malloc(sizeof(Value));

    case 't':
      // True value
      parser->pos += 4;
      return malloc(sizeof(Value));

    case 'f':
      // False value
      parser->pos += 5;
      return malloc(sizeof(Value));

    case '"':
      // String value
      parser->pos++;
      return malloc(sizeof(Value));

    case '[':
      // Array value
      parser->pos++;
      return malloc(sizeof(Value));

    case '{':
      // Object value
      parser->pos++;
      return malloc(sizeof(Value));

    default:
      // Error
      return NULL;
    }
  }

  return NULL;
}

void print_value(Value *value) {
  switch (value->type) {
  case VALUE_NULL:
    printf(RED "null" RESET);
    break;

  case VALUE_BOOL:
    printf(GREEN "%s" RESET, value->bool_value ? "true" : "false");
    break;

  case VALUE_NUMBER:
    printf(CYAN "%d" RESET, value->number_value);
    break;

  case VALUE_STRING:
    printf("\"%s\"", value->string_value);
    break;

  case VALUE_ARRAY:
    printf("[");
    for (int i = 0; i < value->array_size; i++) {
      if (i > 0) {
        printf(", ");
      }
      print_value(value->array_values[i]);
    }
    printf("]");
    break;

  case VALUE_OBJECT:
    printf("{");
    for (int i = 0; i < value->object_size; i++) {
      if (i > 0) {
        printf(", ");
      }
      printf("\"%s\": ", value->object_keys[i]);
      print_value(value->object_values[i]);
    }
    printf("}");
    break;
  }
}

int main() {
  // Initialize the JSON parser
  JSONParser parser;
  parser.data = "{\n  \"name\": \"John Doe\",\n  \"age\": 30,\n  \"skills\": [\"hacking\", \"coding\", \"cybernetics\"],\n  \"friends\": [\"Jane Doe\", \"Mark Smith\"],\n  \"married\": true\n}";
  parser.len = strlen(parser.data);
  parser.pos = 0;

  // Parse the JSON data
  Value *value = parse_json(&parser);

  // Print the parsed value
  print_value(value);

  // Free the parsed value
  free(value);

  return 0;
}