//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to parse a C syntax statement
void parse_stmt(char *stmt) {
  // Check for a identifier
  if (strncmp(stmt, "int", 3) == 0) {
    // Identify the keyword "int"
    printf("Found keyword 'int'\n");

    // Check for a space
    if (stmt[3] != ' ') {
      printf("Expecting space after 'int'\n");
      return;
    }

    // Parse the variable name
    char *var_name = &stmt[4];
    printf("Variable name: %s\n", var_name);

    // Check for a space
    if (var_name[0] != ' ') {
      printf("Expecting space before variable name\n");
      return;
    }

    // Parse the type specifier
    char *type_spec = &var_name[1];
    printf("Type specifier: %s\n", type_spec);

    // Check for a space
    if (type_spec[0] != ' ') {
      printf("Expecting space after type specifier\n");
      return;
    }

    // Parse the initialization
    char *init = &type_spec[1];
    printf("Initialization: %s\n", init);
  } else {
    printf("Unsupported statement: %s\n", stmt);
  }
}

int main() {
  char stmt1[] = "int x = 5;";
  char stmt2[] = "float y = 3.14;";
  char stmt3[] = "char z = 'a';";

  parse_stmt(stmt1);
  parse_stmt(stmt2);
  parse_stmt(stmt3);

  return 0;
}