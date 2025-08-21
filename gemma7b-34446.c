//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CalculatorState {
  char buffer[MAX_BUFFER_SIZE];
  int pointer;
  double result;
} CalculatorState;

CalculatorState state;

void initializeState() {
  state.pointer = 0;
  state.result = 0.0;
  state.buffer[0] = '\0';
}

void addToBuffer(char character) {
  if (state.pointer >= MAX_BUFFER_SIZE - 1) {
    return;
  }

  state.buffer[state.pointer++] = character;
  state.buffer[state.pointer] = '\0';
}

void calculateResult() {
  double number1 = atof(state.buffer);
  double number2 = atof(state.buffer + state.pointer + 1);

  switch (state.buffer[state.pointer]) {
    case '+':
      state.result = number1 + number2;
      break;
    case '-':
      state.result = number1 - number2;
      break;
    case '*':
      state.result = number1 * number2;
      break;
    case '/':
      if (number2 == 0) {
        return;
      }
      state.result = number1 / number2;
      break;
  }
}

int main() {
  initializeState();

  char character;

  printf("Enter an expression: ");

  while ((character = getchar()) != '\n') {
    addToBuffer(character);
  }

  calculateResult();

  printf("The result is: %.2lf\n", state.result);

  return 0;
}