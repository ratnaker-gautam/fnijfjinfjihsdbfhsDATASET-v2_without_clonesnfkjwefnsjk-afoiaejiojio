//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char *expression = "((x + 5) * 2) - 3";
  parse_expression(expression);
  return 0;
}

void parse_expression(char *expression) {
  // Tokenization
  char *tokens[] = {"(", ")", "+", "*", "-", ")", "x", " ", ""};
  int i = 0, token_count = 0;
  for (i = 0; expression[i] != '\0'; i++) {
    for (int j = 0; tokens[j] != NULL; j++) {
      if (expression[i] == tokens[j][0]) {
        tokens[token_count++] = expression + i;
      }
    }
  }

  // Parentheses Balancing
  balance_parentheses(tokens);

  // Expression Evaluation
  evaluate_expression(tokens);
}

void balance_parentheses(char **tokens) {
  int i = 0, balanced = 0;
  for (i = 0; tokens[i] != NULL; i++) {
    if (strcmp(tokens[i], "(") == 0) {
      balanced++;
    } else if (strcmp(tokens[i], ")") == 0) {
      if (balanced > 0) {
        balanced--;
      } else {
        printf("Error: Parentheses imbalance.\n");
        exit(1);
      }
    }
  }

  if (balanced > 0) {
    printf("Error: Parentheses imbalance.\n");
    exit(1);
  }
}

void evaluate_expression(char **tokens) {
  int i = 0, result = 0;
  for (i = 0; tokens[i] != NULL; i++) {
    if (strcmp(tokens[i], "x") == 0) {
      result = result + 5;
    } else if (tokens[i][0] >= '0' && tokens[i][0] <= '9') {
      result = result * atoi(tokens[i]);
    } else if (tokens[i][0] == '+') {
      result = result + atoi(tokens[i + 1]);
    } else if (tokens[i][0] == '-') {
      result = result - atoi(tokens[i + 1]);
    }
  }

  printf("The result is: %d\n", result);
}