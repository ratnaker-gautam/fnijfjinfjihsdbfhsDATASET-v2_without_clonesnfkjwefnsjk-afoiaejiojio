//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_NUM_OPERATIONS 5

// Define a struct to represent a math expression
typedef struct {
  char op[2];  // Operation (e.g. "+" or "-")
  int num1;   // First number
  int num2;   // Second number
} math_expression;

// Function to evaluate a math expression
int evaluate(math_expression exp) {
  int result;
  switch (exp.op[0]) {
    case '+':
      result = exp.num1 + exp.num2;
      break;
    case '-':
      result = exp.num1 - exp.num2;
      break;
    case '*':
      result = exp.num1 * exp.num2;
      break;
    case '/':
      result = exp.num1 / exp.num2;
      break;
    default:
      result = -1; // Error: invalid operation
      break;
  }
  return result;
}

// Function to generate a random math expression
math_expression generate_expression() {
  int num1, num2;
  char op;

  do {
    // Generate a random operation
    op = '+';  // Initialize to "+"
    switch (rand() % 4) {
      case 0:
        op = '-';  // 25% chance of being "-"
      case 1:
        op = '*';  // 25% chance of being "*"
      case 2:
        op = '/';  // 25% chance of being "/"
      case 3:
        op = ' ';  // 25% chance of being space
    }

    // Generate random numbers
    num1 = rand() % 100;
    num2 = rand() % 100;

    // Check if the expression is valid
    if (num1 < 0 || num2 < 0 || num1 > 100 || num2 > 100) {
      num1 = rand() % 100;
      num2 = rand() % 100;
    }
  } while (num1 == num2 || num1 < 0 || num2 < 0);

  // Create the math expression struct
  math_expression exp = {op, num1, num2};

  return exp;
}

int main() {
  srand(time(NULL));  // Seed the random number generator

  // Generate a random math expression
  math_expression exp = generate_expression();

  // Evaluate the expression
  int result = evaluate(exp);

  // Print the result
  printf("The result of %c%d %c%d is %d\n",
         exp.op[0], exp.num1, exp.op[1], exp.num2, result);

  return 0;
}