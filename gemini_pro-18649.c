//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Let's dive into the world of math with this thrilling exercise program!

  // 1. The mighty Pythagorean theorem!
  float a, b, c;
  printf("Prepare to witness the power of Pythagoras! Enter the lengths of two sides of a right triangle:\n");
  scanf("%f %f", &a, &b);
  c = sqrt(pow(a, 2) + pow(b, 2));
  printf("Behold! The length of the hypotenuse is: %f\n", c);

  // 2. The enchanting circle!
  float radius;
  printf("Let's explore the wonders of the circle! Enter the radius:\n");
  scanf("%f", &radius);
  float circumference = 2 * M_PI * radius;
  float area = M_PI * pow(radius, 2);
  printf("Ta-da! The circumference is: %f\n", circumference);
  printf("And the area is: %f\n", area);

  // 3. The enigmatic factorial!
  int number;
  printf("Let's conquer the factorial frontier! Enter a non-negative integer:\n");
  scanf("%d", &number);
  int factorial = 1;
  for (int i = 1; i <= number; i++) {
    factorial *= i;
  }
  printf("Marvel at the factorial of %d: %d\n", number, factorial);

  // 4. The magnificent exponents!
  float base, exponent;
  printf("Prepare to ascend the heights of exponents! Enter the base and the exponent:\n");
  scanf("%f %f", &base, &exponent);
  float result = pow(base, exponent);
  printf("Witness the power unleashed: %f raised to the power of %f is %f\n", base, exponent, result);

  // 5. The intriguing logarithms!
  float number_to_log;
  printf("Let's unravel the secrets of logarithms! Enter a positive number:\n");
  scanf("%f", &number_to_log);
  float log_result = log(number_to_log);
  printf("Behold the logarithm: log(%f) is %f\n", number_to_log, log_result);

  // 6. The thrilling trigonometric adventures!
  float angle;
  printf("Embark on a trigonometric quest! Enter an angle in degrees:\n");
  scanf("%f", &angle);
  float sin_result = sin(angle * M_PI / 180);
  float cos_result = cos(angle * M_PI / 180);
  float tan_result = tan(angle * M_PI / 180);
  printf("Unleash the power of trigonometry: sin(%f) = %f, cos(%f) = %f, tan(%f) = %f\n", angle, sin_result, angle, cos_result, angle, tan_result);

  // 7. The wondrous random number generator!
  printf("Prepare to witness the magic of randomness! Press enter to generate a random number between 0 and 1:\n");
  getchar();
  float random_number = (float)rand() / RAND_MAX;
  printf("Behold the randomness: %f\n", random_number);

  // 8. The enigmatic statistics!
  int data[10];
  printf("Let's crunch some numbers! Enter 10 integers:\n");
  for (int i = 0; i < 10; i++) {
    scanf("%d", &data[i]);
  }
  float sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += data[i];
  }
  float average = sum / 10;
  int minimum = data[0];
  int maximum = data[0];
  for (int i = 0; i < 10; i++) {
    if (data[i] < minimum) {
      minimum = data[i];
    }
    if (data[i] > maximum) {
      maximum = data[i];
    }
  }
  printf("Here are some juicy statistics:\n");
  printf("Average: %f\n", average);
  printf("Minimum: %d\n", minimum);
  printf("Maximum: %d\n", maximum);

  printf("Congratulations, you've conquered the world of math with this thrilling exercise program!");

  return 0;
}