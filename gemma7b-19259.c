//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: irregular
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct _SyntaxNode {
  char *lexeme;
  struct _SyntaxNode *next;
} SyntaxNode;

SyntaxNode *parse_syntax(char *source) {
  SyntaxNode *head = NULL;
  SyntaxNode *curr = NULL;

  char buffer[MAX_BUFFER_SIZE];
  int i = 0;

  while (*source) {
    // Ignore whitespace
    if (isspace(*source)) {
      source++;
      continue;
    }

    // Extract lexeme
    buffer[i] = *source;
    i++;

    // End of lexeme reached
    if (isspace(*source) || *source == '\0') {
      buffer[i] = '\0';
      SyntaxNode *newNode = malloc(sizeof(SyntaxNode));
      newNode->lexeme = strdup(buffer);
      newNode->next = NULL;

      if (head == NULL) {
        head = newNode;
      } else {
        curr->next = newNode;
      }

      curr = newNode;
      i = 0;
    }
  }

  return head;
}

int main() {
  char *source = "This is a C syntax parsing example.";

  SyntaxNode *head = parse_syntax(source);

  SyntaxNode *curr = head;
  while (curr) {
    printf("%s ", curr->lexeme);
    curr = curr->next;
  }

  return 0;
}