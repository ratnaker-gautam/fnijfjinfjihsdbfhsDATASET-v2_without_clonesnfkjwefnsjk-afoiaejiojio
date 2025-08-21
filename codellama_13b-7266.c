//Code Llama-13B DATASET v1.0 Category: Syntax parsing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a given string is a valid C syntax
bool is_valid_c_syntax(const char *str) {
  // Check if the string is NULL or empty
  if (!str || !str[0]) {
    return false;
  }

  // Check if the string is a reserved keyword
  if (strcmp(str, "if") == 0 || strcmp(str, "else") == 0 || strcmp(str, "while") == 0 || strcmp(str, "for") == 0) {
    return false;
  }

  // Check if the string is a data type
  if (strcmp(str, "int") == 0 || strcmp(str, "char") == 0 || strcmp(str, "float") == 0 || strcmp(str, "double") == 0) {
    return false;
  }

  // Check if the string is a variable name
  if (str[0] >= 'a' && str[0] <= 'z') {
    for (int i = 1; i < strlen(str); i++) {
      if (!isalpha(str[i]) && str[i] != '_') {
        return false;
      }
    }
    return true;
  }

  // Check if the string is an operator
  if (strcmp(str, "+") == 0 || strcmp(str, "-") == 0 || strcmp(str, "*") == 0 || strcmp(str, "/") == 0) {
    return false;
  }

  // Check if the string is a punctuator
  if (strcmp(str, "{") == 0 || strcmp(str, "}") == 0 || strcmp(str, "(") == 0 || strcmp(str, ")") == 0 || strcmp(str, ";") == 0) {
    return false;
  }

  // If none of the above conditions are met, then the string is not a valid C syntax
  return false;
}

int main() {
  // Test the is_valid_c_syntax function
  printf("Valid C syntax: %d\n", is_valid_c_syntax("if"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("else"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("while"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("for"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("int"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("char"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("float"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("double"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("var"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("="));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("+"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("-"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("*"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("/"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("{"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("}"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax("("));
  printf("Valid C syntax: %d\n", is_valid_c_syntax(")"));
  printf("Valid C syntax: %d\n", is_valid_c_syntax(";"));
  return 0;
}