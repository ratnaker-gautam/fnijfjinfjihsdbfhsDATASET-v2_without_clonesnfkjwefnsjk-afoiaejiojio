//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to parse a C statement
void parse_stmt(char *stmt) {
  // Statement starts with a keyword
  if (*stmt == 'if' || *stmt == 'while' || *stmt == 'for') {
    // Parse the keyword and the condition
    char *keyword = stmt;
    stmt += strcspn(stmt, " \t\n");
    if (*stmt == 'if') {
      // If statement
      if (*stmt == '(') {
        // Parse the condition
        char *cond = stmt + 1;
        stmt += strcspn(cond, " \t\n");
        if (*stmt != ')') {
          // Parse the statement
          char *stmt_end = strchr(stmt, ')');
          *stmt_end = 0;
          parse_stmt(stmt);
          stmt = stmt_end + 1;
        }
      } else {
        // If statement without parentheses
        parse_stmt(stmt);
      }
    } else if (*stmt == 'while') {
      // While statement
      if (*stmt == '(') {
        // Parse the condition
        char *cond = stmt + 1;
        stmt += strcspn(cond, " \t\n");
        if (*stmt != ')') {
          // Parse the statement
          char *stmt_end = strchr(stmt, ')');
          *stmt_end = 0;
          parse_stmt(stmt);
          stmt = stmt_end + 1;
        }
      } else {
        // While statement without parentheses
        parse_stmt(stmt);
      }
    } else {
      // For statement
      if (*stmt == '(') {
        // Parse the condition
        char *cond = stmt + 1;
        stmt += strcspn(cond, " \t\n");
        if (*stmt != ')') {
          // Parse the statement
          char *stmt_end = strchr(stmt, ')');
          *stmt_end = 0;
          parse_stmt(stmt);
          stmt = stmt_end + 1;
        }
      } else {
        // For statement without parentheses
        parse_stmt(stmt);
      }
    }
  } else {
    // Statement is not a keyword
    printf("Error: %s is not a valid C keyword\n", stmt);
  }
}

int main() {
  char stmt[100];

  // Parse the first statement
  printf("Enter the first statement: ");
  fgets(stmt, 100, stdin);
  parse_stmt(stmt);

  // Parse the second statement
  printf("Enter the second statement: ");
  fgets(stmt, 100, stdin);
  parse_stmt(stmt);

  // Parse the third statement
  printf("Enter the third statement: ");
  fgets(stmt, 100, stdin);
  parse_stmt(stmt);

  return 0;
}