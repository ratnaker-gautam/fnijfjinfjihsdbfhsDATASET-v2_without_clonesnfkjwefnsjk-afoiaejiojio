//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096

typedef struct {
  char *buffer;
  size_t size;
  size_t pos;
} json_parser_t;

json_parser_t *json_parser_init(const char *json_string) {
  json_parser_t *parser = malloc(sizeof(json_parser_t));
  if (!parser) {
    return NULL;
  }

  parser->buffer = malloc(BUFFER_SIZE);
  if (!parser->buffer) {
    free(parser);
    return NULL;
  }

  parser->size = strlen(json_string);
  strcpy(parser->buffer, json_string);
  parser->pos = 0;

  return parser;
}

void json_parser_free(json_parser_t *parser) {
  if (!parser) {
    return;
  }

  free(parser->buffer);
  free(parser);
}

int json_parser_next(json_parser_t *parser) {
  if (!parser) {
    return -1;
  }

  if (parser->pos < parser->size) {
    char c = parser->buffer[parser->pos++];

    switch (c) {
      case ' ':
      case '\t':
      case '\n':
      case '\r':
        return json_parser_next(parser);
      case '"':
        return '"';
      case '{':
        return '{';
      case '}':
        return '}';
      case '[':
        return '[';
      case ']':
        return ']';
      case ':':
        return ':';
      case ',':
        return ',';
      default:
        return c;
    }
  }

  return -1;
}

char *json_parser_get_string(json_parser_t *parser) {
  if (!parser) {
    return NULL;
  }

  if (json_parser_next(parser) != '"') {
    return NULL;
  }

  char *string = malloc(BUFFER_SIZE);
  if (!string) {
    return NULL;
  }

  size_t len = 0;
  while (1) {
    int c = json_parser_next(parser);
    if (c == -1) {
      break;
    } else if (c == '"') {
      break;
    } else {
      string[len++] = (char)c;
    }
  }

  string[len] = '\0';
  return string;
}

double json_parser_get_number(json_parser_t *parser) {
  if (!parser) {
    return 0.0;
  }

  char *number = malloc(BUFFER_SIZE);
  if (!number) {
    return 0.0;
  }

  size_t len = 0;
  int c;
  do {
    c = json_parser_next(parser);
    if (c == -1) {
      break;
    } else if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == ',' || c == '}' || c == ']') {
      break;
    } else {
      number[len++] = (char)c;
    }
  } while (1);

  number[len] = '\0';
  return strtod(number, NULL);
}

int main() {
  char *json_string = "{ \"name\": \"John Doe\", \"age\": 30, \"hobbies\": [ \"reading\", \"writing\", \"coding\" ] }";
  json_parser_t *parser = json_parser_init(json_string);

  int c;
  while ((c = json_parser_next(parser)) != -1) {
    switch (c) {
      case '"':
        printf("String: %s\n", json_parser_get_string(parser));
        break;
      case '{':
        printf("Object start\n");
        break;
      case '}':
        printf("Object end\n");
        break;
      case '[':
        printf("Array start\n");
        break;
      case ']':
        printf("Array end\n");
        break;
      case ':':
        printf("Key-value separator\n");
        break;
      case ',':
        printf("Value separator\n");
        break;
      default:
        printf("Number: %f\n", json_parser_get_number(parser));
        break;
    }
  }

  json_parser_free(parser);
  return 0;
}