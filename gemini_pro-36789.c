//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 100

typedef enum {
  TOKEN_EOF,
  TOKEN_NUMBER,
  TOKEN_STRING,
  TOKEN_IDENTIFIER,
  TOKEN_KEYWORD,
  TOKEN_OPERATOR,
  TOKEN_PUNCTUATOR,
  TOKEN_COMMENT,
  TOKEN_UNKNOWN
} token_type;

typedef struct {
  token_type type;
  char *value;
} token;

typedef struct {
  char *source;
  int pos;
  token current;
} parser;

static char *keywords[] = {"int", "float", "double", "char", "void", "return"};
static char *operators[] = {"+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">="};
static char *punctuators[] = {";", ",", "(", ")", "[", "]", "{", "}"};

void init_parser(parser *p, char *source) {
  p->source = source;
  p->pos = 0;
  p->current.type = TOKEN_EOF;
  p->current.value = NULL;
}

void next_token(parser *p) {
  char c;

  // Skip whitespace
  while (isspace(p->source[p->pos])) {
    p->pos++;
  }

  // End of file
  if (p->source[p->pos] == '\0') {
    p->current.type = TOKEN_EOF;
    return;
  }

  // Number
  if (isdigit(p->source[p->pos])) {
    int start = p->pos;
    while (isdigit(p->source[p->pos])) {
      p->pos++;
    }
    int len = p->pos - start;
    p->current.type = TOKEN_NUMBER;
    p->current.value = strndup(p->source + start, len);
    return;
  }

  // String
  if (p->source[p->pos] == '"') {
    int start = p->pos + 1;
    while (p->source[p->pos] != '"') {
      p->pos++;
    }
    int len = p->pos - start;
    p->current.type = TOKEN_STRING;
    p->current.value = strndup(p->source + start, len);
    p->pos++;
    return;
  }

  // Identifier
  if (isalpha(p->source[p->pos])) {
    int start = p->pos;
    while (isalnum(p->source[p->pos])) {
      p->pos++;
    }
    int len = p->pos - start;
    p->current.type = TOKEN_IDENTIFIER;
    p->current.value = strndup(p->source + start, len);
    return;
  }

  // Keyword
  for (int i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
    int len = strlen(keywords[i]);
    if (strncmp(p->source + p->pos, keywords[i], len) == 0) {
      p->current.type = TOKEN_KEYWORD;
      p->current.value = strndup(keywords[i], len);
      p->pos += len;
      return;
    }
  }

  // Operator
  for (int i = 0; i < sizeof(operators) / sizeof(char *); i++) {
    int len = strlen(operators[i]);
    if (strncmp(p->source + p->pos, operators[i], len) == 0) {
      p->current.type = TOKEN_OPERATOR;
      p->current.value = strndup(operators[i], len);
      p->pos += len;
      return;
    }
  }

  // Punctuator
  for (int i = 0; i < sizeof(punctuators) / sizeof(char *); i++) {
    int len = strlen(punctuators[i]);
    if (strncmp(p->source + p->pos, punctuators[i], len) == 0) {
      p->current.type = TOKEN_PUNCTUATOR;
      p->current.value = strndup(punctuators[i], len);
      p->pos += len;
      return;
    }
  }

  // Comment
  if (p->source[p->pos] == '/' && p->source[p->pos + 1] == '/') {
    while (p->source[p->pos] != '\n') {
      p->pos++;
    }
    p->pos++;
    next_token(p);
    return;
  }

  // Unknown
  p->current.type = TOKEN_UNKNOWN;
  p->current.value = NULL;
  p->pos++;
}

void print_token(token *t) {
  switch (t->type) {
  case TOKEN_EOF:
    printf("EOF");
    break;
  case TOKEN_NUMBER:
    printf("NUMBER(%s)", t->value);
    break;
  case TOKEN_STRING:
    printf("STRING(%s)", t->value);
    break;
  case TOKEN_IDENTIFIER:
    printf("IDENTIFIER(%s)", t->value);
    break;
  case TOKEN_KEYWORD:
    printf("KEYWORD(%s)", t->value);
    break;
  case TOKEN_OPERATOR:
    printf("OPERATOR(%s)", t->value);
    break;
  case TOKEN_PUNCTUATOR:
    printf("PUNCTUATOR(%s)", t->value);
    break;
  case TOKEN_COMMENT:
    printf("COMMENT(%s)", t->value);
    break;
  case TOKEN_UNKNOWN:
    printf("UNKNOWN(%s)", t->value);
    break;
  }
}

int main() {
  char *source = "int main() { return 0; }";

  parser p;
  init_parser(&p, source);

  while (p.current.type != TOKEN_EOF) {
    next_token(&p);
    print_token(&p.current);
    printf("\n");
  }

  return 0;
}