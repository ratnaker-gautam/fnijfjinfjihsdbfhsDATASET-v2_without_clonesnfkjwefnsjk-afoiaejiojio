//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOKENS 100

typedef struct Token {
  char type;
  char value[MAX_TOKENS];
  struct Token* next;
} Token;

void parse_c_syntax(char* source) {
  Token* head = NULL;
  Token* tail = NULL;

  // Tokenize the source code
  char* token = strtok(source, "());{},[]+-*/%=<>");

  // While there are tokens to parse
  while (token) {
    Token* new_token = malloc(sizeof(Token));
    new_token->type = token[0];
    new_token->value[0] = token[0];
    new_token->next = NULL;

    // If the head is NULL, make it the head of the list
    if (head == NULL) {
      head = new_token;
      tail = new_token;
    } else {
      tail->next = new_token;
      tail = new_token;
    }

    // Get the next token
    token = strtok(NULL, "());{},[]+-*/%=<>");
  }

  // Print the tokens
  for (Token* current = head; current; current = current->next) {
    printf("%c ", current->type);
    printf("%s ", current->value);
    printf("\n");
  }

  free(head);
}

int main() {
  parse_c_syntax("int main() { return 0; }");
  parse_c_syntax("printf(\"Hello, world!\");");

  return 0;
}