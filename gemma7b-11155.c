//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_position = 0;
double result = 0;

void clear_buffer()
{
  buffer_position = 0;
  result = 0;
}

void add_number(double number)
{
  if (buffer_position >= MAX_BUFFER_SIZE - 1)
  {
    return;
  }

  buffer[buffer_position++] = number;
  result += number;
}

void add_operator(char operator)
{
  if (buffer_position >= MAX_BUFFER_SIZE - 1)
  {
    return;
  }

  buffer[buffer_position++] = operator;
}

void calculate()
{
  double second_number = 0;

  switch (buffer[buffer_position - 1])
  {
    case '+':
      second_number = atof(buffer[buffer_position - 2]) + result;
      break;
    case '-':
      second_number = atof(buffer[buffer_position - 2]) - result;
      break;
    case '*':
      second_number = atof(buffer[buffer_position - 2]) * result;
      break;
    case '/':
      second_number = atof(buffer[buffer_position - 2]) / result;
      break;
  }

  result = second_number;
}

int main()
{
  clear_buffer();

  // Add numbers and operators
  add_number(5);
  add_operator('+');
  add_number(10);
  add_operator('-');
  add_number(20);
  add_operator('*');
  add_number(30);
  add_operator('/');

  // Calculate the result
  calculate();

  // Print the result
  printf("The result is: %.2lf\n", result);

  return 0;
}