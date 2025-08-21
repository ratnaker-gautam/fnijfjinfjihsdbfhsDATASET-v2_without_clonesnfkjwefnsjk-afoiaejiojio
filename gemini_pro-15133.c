//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAG_LENGTH 100
#define MAX_ATTR_LENGTH 100
#define MAX_ATTR_COUNT 10

struct attr {
  char name[MAX_ATTR_LENGTH];
  char value[MAX_ATTR_LENGTH];
};

struct tag {
  char name[MAX_TAG_LENGTH];
  int attr_count;
  struct attr attrs[MAX_ATTR_COUNT];
};

struct xml_parser {
  char *input;
  int input_length;
  int current_pos;
  struct tag current_tag;
};

void init_parser(struct xml_parser *parser, char *input, int input_length) {
  parser->input = input;
  parser->input_length = input_length;
  parser->current_pos = 0;
}

int get_char(struct xml_parser *parser) {
  if (parser->current_pos < parser->input_length) {
    return parser->input[parser->current_pos++];
  } else {
    return -1;
  }
}

void skip_whitespace(struct xml_parser *parser) {
  int c;
  do {
    c = get_char(parser);
  } while (isspace(c));
  parser->current_pos--;
}

int parse_tag_name(struct xml_parser *parser) {
  int c;
  int i = 0;
  skip_whitespace(parser);
  c = get_char(parser);
  if (c == '<') {
    c = get_char(parser);
    while (isalpha(c) || c == '_') {
      parser->current_tag.name[i++] = c;
      c = get_char(parser);
    }
    parser->current_tag.name[i] = '\0';
    if (c == '>') {
      return 1;
    } else {
      return 0;
    }
  } else {
    return 0;
  }
}

int parse_attr(struct xml_parser *parser) {
  int c;
  int i = 0;
  skip_whitespace(parser);
  c = get_char(parser);
  while (isalpha(c) || c == '_') {
    parser->current_tag.attrs[parser->current_tag.attr_count].name[i++] = c;
    c = get_char(parser);
  }
  parser->current_tag.attrs[parser->current_tag.attr_count].name[i] = '\0';
  if (c == '=') {
    c = get_char(parser);
    i = 0;
    while (isalpha(c) || c == '_' || c == '-') {
      parser->current_tag.attrs[parser->current_tag.attr_count].value[i++] = c;
      c = get_char(parser);
    }
    parser->current_tag.attrs[parser->current_tag.attr_count].value[i] = '\0';
    parser->current_tag.attr_count++;
    return 1;
  } else {
    return 0;
  }
}

int parse_tag(struct xml_parser *parser) {
  int c;
  skip_whitespace(parser);
  c = get_char(parser);
  if (c == '<') {
    if (parse_tag_name(parser)) {
      while (parse_attr(parser)) {}
      return 1;
    } else {
      return 0;
    }
  } else {
    return 0;
  }
}

void print_tag(struct tag *tag) {
  int i;
  printf("<%s", tag->name);
  for (i = 0; i < tag->attr_count; i++) {
    printf(" %s=\"%s\"", tag->attrs[i].name, tag->attrs[i].value);
  }
  printf(">");
}

int main() {
  char *input = "<root><child attr1=\"value1\" attr2=\"value2\"/></root>";
  int input_length = strlen(input);
  struct xml_parser parser;
  init_parser(&parser, input, input_length);
  while (parse_tag(&parser)) {
    print_tag(&parser.current_tag);
  }
  return 0;
}