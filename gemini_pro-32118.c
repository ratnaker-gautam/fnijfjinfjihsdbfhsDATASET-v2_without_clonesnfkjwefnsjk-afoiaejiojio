//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to handle errors
void error(char *msg) {
  fprintf(stderr, "%s\n", msg);
  exit(1);
}

// Function to perform the specified operation
double operate(char op, double a, double b) {
  switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return a / b;
    case '^': return pow(a, b);
    default: error("Invalid operator");
  }
}

// Function to read a line from the standard input
char *readline() {
  char *buf = malloc(1024);
  if (!buf) error("Out of memory");
  if (fgets(buf, 1024, stdin) == NULL) error("Could not read line");
  return buf;
}

// Function to parse a line into an operation and two operands
int parse(char *line, char *op, double *a, double *b) {
  char *temp;
  if (sscanf(line, "%lf %c %lf", a, op, b) != 3) return 0;
  return 1;
}

// Function to print the result of an operation
void print_result(double result) {
  printf("%f\n", result);
}

// Function to run the calculator
void run() {
  char *line;
  char op;
  double a, b, result;
  while ((line = readline())) {
    if (parse(line, &op, &a, &b)) {
      result = operate(op, a, b);
      print_result(result);
    } else {
      error("Invalid input");
    }
    free(line);
  }
}

// Main function
int main() {
  run();
  return 0;
}