//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to parse a C statement and print its syntax
void parse_stmt(char *stmt) {
  char *ptr = stmt;
  char *type = NULL;
  char *ident = NULL;
  int i = 0;

  // Check for invalid statements
  if (strlen(stmt) == 0 || stmt[0] == '/' || stmt[0] == '/' || stmt[0] == '\n') {
    printf("Invalid statement: %s\n", stmt);
    return;
  }

  // Parse statement type (declaration, assignment, etc.)
  if (strcmp(stmt, "int") == 0) {
    type = "integer";
  } else if (strcmp(stmt, "float") == 0) {
    type = "floating-point";
  } else if (strcmp(stmt, "char") == 0) {
    type = "character";
  } else if (strcmp(stmt, "void") == 0) {
    type = "void";
  } else {
    printf("Invalid statement type: %s\n", stmt);
    return;
  }

  // Parse identifier (if any)
  if ((ptr = strchr(stmt, ' ')) != NULL) {
    *ptr = '\0';
    ident = ptr + 1;
  }

  // Print syntax
  printf("Statement: %s (%s %s)\n", stmt, type, ident);
}

int main() {
  char stmt[100];

  // Get statements from user
  printf("Enter a C statement: ");
  fgets(stmt, 100, stdin);

  // Parse statement
  parse_stmt(stmt);

  return 0;
}