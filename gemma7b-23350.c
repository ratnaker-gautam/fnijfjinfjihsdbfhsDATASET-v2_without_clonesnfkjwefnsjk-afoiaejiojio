//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 256

void display_menu() {
  printf("\nWelcome to the Scientific Calculator!\n");
  printf("Please select an option:\n");
  printf("1. Basic Operations (+, -, *, /)\n");
  printf("2. Exponentiations (^)\n");
  printf("3. Square Roots (\sqrt)\n");
  printf("4. Logarithms (log, log10)\n");
  printf("5. Trigonometric Functions (sin, cos, tan)\n");
  printf("Enter your selection: ");
}

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int selection;
  float number1, number2;

  display_menu();
  scanf("%d", &selection);

  switch (selection) {
    case 1:
      printf("Enter two numbers: ");
      scanf("%f %f", &number1, &number2);
      printf("The result is: %.2f\n", number1 + number2);
      break;
    case 2:
      printf("Enter two numbers: ");
      scanf("%f %f", &number1, &number2);
      printf("The result is: %.2f\n", pow(number1, number2));
      break;
    case 3:
      printf("Enter a number: ");
      scanf("%f", &number1);
      printf("The result is: %.2f\n", sqrt(number1));
      break;
    case 4:
      printf("Enter a number: ");
      scanf("%f", &number1);
      printf("Logarithm (log): %.2f\n", log(number1));
      printf("Logarithm (log10): %.2f\n", log10(number1));
      break;
    case 5:
      printf("Enter a number: ");
      scanf("%f", &number1);
      printf("Sin: %.2f\n", sin(number1));
      printf("Cos: %.2f\n", cos(number1));
      printf("Tan: %.2f\n", tan(number1));
      break;
    default:
      printf("Invalid selection.\n");
  }

  return 0;
}