//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A little bit of surprise...
#define SYNTAX_ERROR "Wait, what did you just say?"

// Types 
typedef char Token;
typedef struct Node Node;

// Nodes
struct Node {
  Token token;
  Node *child;
  Node *sibling;
};

// Parsing functions
Node *parse_expr();
Node *parse_stmt();
Node *parse_block();

// Surprise, surprise!
int main() {
  char input[1024];
  printf("Enter your C code (max 1024 chars): ");
  scanf("%s", input);

  // Parse the input
  Node *ast = parse_expr(input);

  if (ast == NULL) {
    printf("%s\n", SYNTAX_ERROR);
  } else {
    // Surprise! We got an AST!
    printf("Woohoo! Here's your AST: \n");
    print_ast(ast);
  }

  return 0;
}

// Surprise, surprise!
Node *parse_expr(char *input) {
  // ...
}

// Surprise, surprise!
Node *parse_stmt(char *input) {
  // ...
}

// Surprise, surprise!
Node *parse_block(char *input) {
  // ...
}

// Surprise, surprise!
void print_ast(Node *ast) {
  // ...
}

// Surprise, surprise!
int is_valid_token(Token token) {
  // ...
}

// Surprise, surprise!
char *get_next_token(char **input) {
  // ...
}

// Surprise, surprise!
void syntax_error(char *input) {
  // ...
}