//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1024

typedef struct Token {
  char *lexeme;
  int type;
  struct Token *next;
} Token;

Token *parse_c_syntax(char *source) {
  Token *head = NULL;
  Token *tail = NULL;

  // Lexical analysis
  char *p = source;
  char *tokens[MAX_TOKENS];
  int token_count = 0;
  while (p) {
    // Identifier
    if (*p >= 'a' && *p <= 'z') {
      tokens[token_count++] = strdup(p);
    }
    // Keyword
    else if (*p >= 'A' && *p <= 'Z') {
      tokens[token_count++] = strdup(p);
    }
    // Operator
    else if (*p >= '+') {
      tokens[token_count++] = strdup(p);
    }
    // Punctuation
    else if (*p == '.' || *p == ',' || *p == ';') {
      tokens[token_count++] = strdup(p);
    }
    p++;
  }

  // Syntax analysis
  for (int i = 0; i < token_count; i++) {
    Token *new_token = malloc(sizeof(Token));
    new_token->lexeme = tokens[i];
    new_token->type = i;
    new_token->next = NULL;

    if (head == NULL) {
      head = new_token;
      tail = new_token;
    } else {
      tail->next = new_token;
      tail = new_token;
    }
  }

  return head;
}

int main() {
  char *source = "int main() { return 0; }";
  Token *head = parse_c_syntax(source);

  for (Token *token = head; token; token = token->next) {
    printf("%s (%d)\n", token->lexeme, token->type);
  }

  return 0;
}