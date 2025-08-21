//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: funny
#include <stdio.h>

int main() {
  char op;
  float num1, num2;
  
  printf("*+*/Welcome to the wacky world of the Scientific Calculator!*/+*");

  printf("\nWhat's the operation today, my friend? (+,-,/,*,%,p,s,c,t,e): ");
  scanf(" %c", &op);

  printf("Now, give me the first number, the star of our show: ");
  scanf(" %f", &num1);

  if (op != 'p' && op != 's' && op != 'c' && op != 't' && op != 'e') {
    printf("And the second number, its trusty sidekick: ");
    scanf(" %f", &num2);
  }

  switch (op) {
    case '+':
      printf("The sum of %f and %f is %f. Voila!", num1, num2, num1 + num2);
      break;
    case '-':
      printf("When %f meets %f, they subtract, and the result is %f. Ta-da!", num1, num2, num1 - num2);
      break;
    case '*':
      printf("Multiplying %f and %f gives us %f. Abracadabra!", num1, num2, num1 * num2);
      break;
    case '/':
      if (num2 == 0) {
        printf("Oops, division by zero is a no-no in our wacky world!");
      } else {
        printf("When %f divides %f, we get %f. Hocus pocus!", num1, num2, num1 / num2);
      }
      break;
    case '%':
      printf("The remainder when %f is divided by %f is %f. Presto!", num1, num2, (int)num1 % (int)num2);
      break;
    case 'p':
      printf("The power of %f raised to %f is %f. Shazam!", num1, num2, pow(num1, num2));
      break;
    case 's':
      printf("The sine of %f is %f. Trigonometry, anyone?", num1, sin(num1));
      break;
    case 'c':
      printf("The cosine of %f is %f. Trigonometry, anyone?", num1, cos(num1));
      break;
    case 't':
      printf("The tangent of %f is %f. Trigonometry, anyone?", num1, tan(num1));
      break;
    case 'e':
      printf("The exponential of %f is %f. Math magic, baby!", num1, exp(num1));
      break;
    default:
      printf("Hey, that's not a valid operation. Try again, silly!");
  }

  printf("\nThanks for playing with our wacky calculator! Come back for more math shenanigans soon!");

  return 0;
}