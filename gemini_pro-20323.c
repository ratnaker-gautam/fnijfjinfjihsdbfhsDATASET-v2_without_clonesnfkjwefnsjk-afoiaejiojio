//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: excited
#include <stdio.h>
#include <math.h>

void main() {
  int choice;
  double num1, num2, result;

  // Welcome to the cosmic playground!
  printf("\nWelcome to the Grandiose Scientific Calculator!\n");
  printf("-------------------------------------------\n");

  // Let's explore the astral options:
  printf("\nChoose a celestial operation:\n");
  printf("1. Stellar Addition (+)\n");
  printf("2. Cosmic Subtraction (-)\n");
  printf("3. Galactic Multiplication (*)\n");
  printf("4. Interstellar Division (/)\n");
  printf("5. Supernova Powers (^)\n");
  printf("6. Lunar Roots (sqrt)\n");
  printf("7. Martian Sines (sin)\n");
  printf("8. Venusian Cosines (cos)\n");
  printf("9. Jovian Tangents (tan)\n");
  printf("10. Saturnian Inverse Hyperbolic Tangents (atanh)\n");
  printf("11. Uranian Natural Logarithms (log)\n");

  // Guide our cosmic explorer:
  printf("\nEnter your chosen operation number: ");
  scanf("%d", &choice);

  // Brace yourself for the celestial calculations!
  printf("\nInput the astral operands:\n");
  printf("First Number (the star): ");
  scanf("%lf", &num1);
  printf("Second Number (the planet): ");
  scanf("%lf", &num2);

  // Initiating the cosmic computations:
  switch (choice) {
    case 1:
      result = num1 + num2;
      printf("\nThe celestial sum shines upon us: %.2lf\n", result);
      break;
    case 2:
      result = num1 - num2;
      printf("\nThe cosmic difference manifests as: %.2lf\n", result);
      break;
    case 3:
      result = num1 * num2;
      printf("\nThe galactic product illuminates the void: %.2lf\n", result);
      break;
    case 4:
      if (num2 != 0) {
        result = num1 / num2;
        printf("\nThe interstellar quotient orbits our minds: %.2lf\n", result);
      } else {
        printf("\nDivision by zero? That's a black hole in our calculations!\n");
      }
      break;
    case 5:
      result = pow(num1, num2);
      printf("\nThe supernova's brilliance blinds our senses: %.2lf\n", result);
      break;
    case 6:
      if (num1 >= 0) {
        result = sqrt(num1);
        printf("\nThe lunar root emerges from the darkness: %.2lf\n", result);
      } else {
        printf("\nImaginary roots? That's like unicorns in space!\n");
      }
      break;
    case 7:
      result = sin(num1);
      printf("\nThe Martian sine sways the celestial dance: %.2lf\n", result);
      break;
    case 8:
      result = cos(num1);
      printf("\nThe Venusian cosine bridges the realms: %.2lf\n", result);
      break;
    case 9:
      if (num1 != (M_PI / 2) && num1 != (3 * M_PI / 2)) {
        result = tan(num1);
        printf("\nThe Jovian tangent ascends the cosmic ladder: %.2lf\n", result);
      } else {
        printf("\nInfinity beckons at the poles of trigonometry!\n");
      }
      break;
    case 10:
      result = atanh(num1);
      printf("\nThe Saturnian twilight casts its spell: %.2lf\n", result);
      break;
    case 11:
      if (num1 > 0) {
        result = log(num1);
        printf("\nThe Uranian logarithm unlocks the cosmic secrets: %.2lf\n", result);
      } else {
        printf("\nYou're trying to log a dark matter, my friend!\n");
      }
      break;
    default:
      printf("\nInvalid operation. You've lost your way in the cosmic maze!\n");
  }

  // Farewell, cosmic explorer!
  printf("\nMay the celestial insights guide your journey through the vast expanse of numbers!\n");
}