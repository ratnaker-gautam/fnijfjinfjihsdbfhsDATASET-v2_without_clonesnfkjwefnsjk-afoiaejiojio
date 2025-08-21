//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JSON_PARSER_MAX_DEPTH 100

typedef struct {
  char *key;
  char *value;
  char *type;
  struct json_parser *child;
  struct json_parser *next;
} json_parser;

json_parser *json_parser_create(char *json) {
  json_parser *parser = malloc(sizeof(json_parser));
  if (parser == NULL) {
    return NULL;
  }
  parser->key = NULL;
  parser->value = NULL;
  parser->type = NULL;
  parser->child = NULL;
  parser->next = NULL;
  if (json_parser_parse(parser, json) == -1) {
    json_parser_free(parser);
    return NULL;
  }
  return parser;
}

int json_parser_parse(json_parser *parser, char *json) {
  char *start = json;
  char *end = json;
  int depth = 0;
  while (*end != '\0') {
    switch (*end) {
      case '{':
        if (depth == JSON_PARSER_MAX_DEPTH) {
          return -1;
        }
        depth++;
        parser->child = json_parser_create(end + 1);
        if (parser->child == NULL) {
          return -1;
        }
        break;
      case '}':
        if (depth == 0) {
          return -1;
        }
        depth--;
        *end = '\0';
        parser->value = start;
        return 0;
      case '"':
        if (*start != '"') {
          return -1;
        }
        start++;
        end++;
        while (*end != '"') {
          if (*end == '\0') {
            return -1;
          }
          end++;
        }
        *end = '\0';
        if (parser->key == NULL) {
          parser->key = start;
        } else {
          parser->value = start;
        }
        start = end + 1;
        break;
      case ':':
        if (parser->key == NULL) {
          return -1;
        }
        *end = '\0';
        parser->type = start;
        start = end + 1;
        break;
      case ',':
        if (parser->key == NULL || parser->value == NULL) {
          return -1;
        }
        *end = '\0';
        parser->next = json_parser_create(end + 1);
        if (parser->next == NULL) {
          return -1;
        }
        start = end + 1;
        break;
      default:
        break;
    }
    end++;
  }
  if (depth != 0) {
    return -1;
  }
  return 0;
}

void json_parser_free(json_parser *parser) {
  if (parser == NULL) {
    return;
  }
  if (parser->key != NULL) {
    free(parser->key);
  }
  if (parser->value != NULL) {
    free(parser->value);
  }
  if (parser->type != NULL) {
    free(parser->type);
  }
  if (parser->child != NULL) {
    json_parser_free(parser->child);
  }
  if (parser->next != NULL) {
    json_parser_free(parser->next);
  }
  free(parser);
}

void json_parser_print(json_parser *parser) {
  if (parser == NULL) {
    return;
  }
  if (parser->key != NULL) {
    printf("%s: ", parser->key);
  }
  if (parser->value != NULL) {
    printf("%s", parser->value);
  }
  if (parser->type != NULL) {
    printf(" (%s)", parser->type);
  }
  if (parser->child != NULL) {
    printf("\n{");
    json_parser_print(parser->child);
    printf("}");
  }
  if (parser->next != NULL) {
    printf(", ");
    json_parser_print(parser->next);
  }
}

int main() {
  char *json = "{\"name\": \"John Doe\", \"age\": 30, \"occupation\": \"Software Engineer\", \"children\": [{\"name\": \"Jane Doe\", \"age\": 5}, {\"name\": \"John Doe Jr.\", \"age\": 3}]}";
  json_parser *parser = json_parser_create(json);
  if (parser == NULL) {
    return 1;
  }
  json_parser_print(parser);
  printf("\n");
  json_parser_free(parser);
  return 0;
}