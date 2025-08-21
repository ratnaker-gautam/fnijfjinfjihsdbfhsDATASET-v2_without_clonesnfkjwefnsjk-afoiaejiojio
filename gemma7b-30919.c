//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOKENS 10

typedef struct Token {
  char* lexeme;
  int type;
  struct Token* next;
} Token;

Token* createToken(char* lexeme, int type) {
  Token* token = malloc(sizeof(Token));
  token->lexeme = strdup(lexeme);
  token->type = type;
  token->next = NULL;
  return token;
}

void parseCSyntax() {
  char* sourceCode = "int main() { return 0; }";
  char** tokens = malloc(MAX_TOKENS * sizeof(char*));
  int tokenIndex = 0;

  // Lexical analysis
  for (int i = 0; i < strlen(sourceCode); i++) {
    char* token = createToken(sourceCode[i], 0);
    tokens[tokenIndex++] = token;
  }

  // Syntax analysis
  Token* currentToken = tokens[0];
  while (currentToken) {
    switch (currentToken->type) {
      case 0:
        printf("Lexeme: %s, Type: Identifier\n", currentToken->lexeme);
        break;
      case 1:
        printf("Lexeme: %s, Type: Operator\n", currentToken->lexeme);
        break;
      case 2:
        printf("Lexeme: %s, Type: Keyword\n", currentToken->lexeme);
        break;
      default:
        break;
    }
    currentToken = currentToken->next;
  }

  free(tokens);
}

int main() {
  parseCSyntax();
  return 0;
}