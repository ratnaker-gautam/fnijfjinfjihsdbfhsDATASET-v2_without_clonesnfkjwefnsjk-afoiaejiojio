//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int pos;
  double result;
} Calculator;

Calculator* createCalculator() {
  Calculator* calc = malloc(sizeof(Calculator));
  calc->pos = 0;
  calc->result = 0.0;
  return calc;
}

void addToBuffer(Calculator* calc, char ch) {
  if (calc->pos >= MAX_BUFFER_SIZE - 1) {
    return;
  }
  calc->buffer[calc->pos++] = ch;
}

double calculate(Calculator* calc) {
  double number = 0.0;
  int i = 0;
  for (i = 0; i < calc->pos; i++) {
    char ch = calc->buffer[i];
    switch (ch) {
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
        number = number * 10 + ch - '0';
        break;
      case '.':
        number = number + 0.1;
        break;
      case '+':
        calc->result += number;
        break;
      case '-':
        calc->result -= number;
        break;
      case '*':
        calc->result *= number;
        break;
      case '/':
        calc->result /= number;
        break;
    }
  }
  return calc->result;
}

int main() {
  Calculator* calc = createCalculator();

  // Calculate 5+3-2*4/2
  addToBuffer(calc, '5');
  addToBuffer(calc, '+');
  addToBuffer(calc, '3');
  addToBuffer(calc, '-');
  addToBuffer(calc, '2');
  addToBuffer(calc, '*');
  addToBuffer(calc, '4');
  addToBuffer(calc, '/');
  addToBuffer(calc, '2');
  addToBuffer(calc, '=');

  double result = calculate(calc);

  printf("The result is: %.2lf\n", result);

  return 0;
}