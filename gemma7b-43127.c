//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
  double accumulator;
  char operator;
  double operand;
  char buffer[MAX_BUFFER_SIZE];
  int bufferIndex;
} Calculator;

Calculator calculator = {0.0, '\0', 0.0, "", 0};

void clearCalculator(void) {
  calculator.accumulator = 0.0;
  calculator.operator = '\0';
  calculator.operand = 0.0;
  calculator.bufferIndex = 0;
  calculator.buffer[0] = '\0';
}

void insertNumber(double num) {
  char number[11];
  sprintf(number, "%lf", num);
  int i = 0;
  for (; number[i] != '\0'; i++) {
    insertCharacter(number[i]);
  }
}

void insertCharacter(char character) {
  if (calculator.bufferIndex >= MAX_BUFFER_SIZE - 1) {
    return;
  }
  calculator.buffer[calculator.bufferIndex++] = character;
  calculator.buffer[calculator.bufferIndex] = '\0';
}

double calculate(char operator, double operand) {
  switch (operator) {
    case '+':
      return calculator.accumulator + operand;
    case '-':
      return calculator.accumulator - operand;
    case '*':
      return calculator.accumulator * operand;
    case '/':
      return calculator.accumulator / operand;
    case '^':
      return pow(calculator.accumulator, operand);
  }
  return 0.0;
}

int main() {
  char input[MAX_BUFFER_SIZE];
  printf("Enter an expression: ");
  fgets(input, MAX_BUFFER_SIZE, stdin);

  double result = 0.0;
  int i = 0;
  for (; input[i] != '\0'; i++) {
    char character = input[i];
    switch (character) {
      case '0':
      case '1':
      case '2':
      case '3':
      case '4':
      case '5':
      case '6':
      case '7':
      case '8':
      case '9':
        insertNumber(character - '0' + 0.0);
        break;
      case '.':
        insertNumber(0.1);
        break;
      case '+':
      case '-':
      case '*':
      case '/':
      case '^':
        calculator.operator = character;
        break;
      case '=':
        result = calculate(calculator.operator, calculator.operand);
        insertNumber(result);
        clearCalculator();
        break;
    }
  }

  if (result != 0.0) {
    printf("The result is: %.2lf\n", result);
  } else {
    printf("Invalid expression.\n");
  }

  return 0;
}