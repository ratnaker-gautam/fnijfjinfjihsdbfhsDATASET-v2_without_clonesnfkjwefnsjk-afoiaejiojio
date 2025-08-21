//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: inquisitive
// Scientific Calculator Implementation

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure for the calculator
typedef struct {
  double result;
  char operation;
} Calculator;

// Define the calculator operations
void calculate(Calculator* calc) {
  switch (calc->operation) {
    case '+':
      calc->result = calc->result + calc->result;
      break;
    case '-':
      calc->result = calc->result - calc->result;
      break;
    case '*':
      calc->result = calc->result * calc->result;
      break;
    case '/':
      calc->result = calc->result / calc->result;
      break;
    case '^':
      calc->result = pow(calc->result, calc->result);
      break;
    case 's':
      calc->result = sin(calc->result);
      break;
    case 'c':
      calc->result = cos(calc->result);
      break;
    case 't':
      calc->result = tan(calc->result);
      break;
    case 'e':
      calc->result = exp(calc->result);
      break;
    case 'l':
      calc->result = log(calc->result);
      break;
    default:
      printf("Invalid operation!\n");
      break;
  }
}

// Define the calculator interface
void calculator(Calculator* calc) {
  char input[100];
  char* endptr;
  double value;

  printf("Welcome to the scientific calculator!\n");
  printf("Enter an expression: ");
  fgets(input, 100, stdin);

  // Parse the input
  value = strtod(input, &endptr);
  calc->result = value;
  calc->operation = *endptr;

  // Perform the calculation
  calculate(calc);

  // Print the result
  printf("Result: %f\n", calc->result);
}

int main() {
  Calculator calc;
  calculator(&calc);
  return 0;
}