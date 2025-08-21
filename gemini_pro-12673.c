//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_LENGTH 1024

int main() {
  // Get the user input
  char input[MAX_INPUT_LENGTH];
  printf("Enter your expression: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Tokenize the input
  char *tokens[10];
  int num_tokens = 0;
  char *token = strtok(input, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  // Evaluate the expression
  double result = 0;
  for (int i = 0; i < num_tokens; i++) {
    if (strcmp(tokens[i], "+") == 0) {
      result += atof(tokens[i+1]);
    } else if (strcmp(tokens[i], "-") == 0) {
      result -= atof(tokens[i+1]);
    } else if (strcmp(tokens[i], "*") == 0) {
      result *= atof(tokens[i+1]);
    } else if (strcmp(tokens[i], "/") == 0) {
      result /= atof(tokens[i+1]);
    } else if (strcmp(tokens[i], "^") == 0) {
      result = pow(result, atof(tokens[i+1]));
    } else if (strcmp(tokens[i], "sin") == 0) {
      result = sin(atof(tokens[i+1]));
    } else if (strcmp(tokens[i], "cos") == 0) {
      result = cos(atof(tokens[i+1]));
    } else if (strcmp(tokens[i], "tan") == 0) {
      result = tan(atof(tokens[i+1]));
    } else if (strcmp(tokens[i], "log") == 0) {
      result = log(atof(tokens[i+1]));
    } else {
      result = atof(tokens[i]);
    }
  }

  // Print the result
  printf("Result: %f\n", result);

  return 0;
}