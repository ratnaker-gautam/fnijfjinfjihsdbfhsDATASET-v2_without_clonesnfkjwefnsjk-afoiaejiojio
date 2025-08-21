//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: calm
// A tranquil symphony of numbers

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A gentle breeze of constants
#define PI 3.14159265
#define E 2.71828183
#define PHI 1.61803399

// A serene function to calculate the area of a circle
double circle_area(double radius) {
  return PI * pow(radius, 2);
}

// A serene function to calculate the volume of a sphere
double sphere_volume(double radius) {
  return (4 / 3) * PI * pow(radius, 3);
}

// A serene function to calculate the surface area of a sphere
double sphere_surface_area(double radius) {
  return 4 * PI * pow(radius, 2);
}

// A serene function to calculate the circumference of a circle
double circle_circumference(double radius) {
  return 2 * PI * radius;
}

// A serene function to calculate the exponential of a number
double exponential(double base, double exponent) {
  return pow(base, exponent);
}

// A serene function to calculate the natural logarithm of a number
double natural_logarithm(double number) {
  return log(number);
}

// A serene function to calculate the common logarithm of a number
double common_logarithm(double number) {
  return log10(number);
}

// A serene function to calculate the sine of an angle
double sine(double angle) {
  return sin(angle);
}

// A serene function to calculate the cosine of an angle
double cosine(double angle) {
  return cos(angle);
}

// A serene function to calculate the tangent of an angle
double tangent(double angle) {
  return tan(angle);
}

// A serene function to calculate the inverse sine of a number
double inverse_sine(double number) {
  return asin(number);
}

// A serene function to calculate the inverse cosine of a number
double inverse_cosine(double number) {
  return acos(number);
}

// A serene function to calculate the inverse tangent of a number
double inverse_tangent(double number) {
  return atan(number);
}

// A serene main function
int main() {
  // A tranquil greeting
  puts("A tranquil symphony of numbers");

  // A gentle prompt for the radius of a circle
  printf("Enter the radius of a circle: ");
  double radius;
  scanf("%lf", &radius);

  // A serene calculation of the area of the circle
  double area = circle_area(radius);
  printf("Area of the circle: %.2lf\n", area);

  // A serene calculation of the circumference of the circle
  double circumference = circle_circumference(radius);
  printf("Circumference of the circle: %.2lf\n", circumference);

  // A tranquil prompt for the base and exponent of an exponential
  printf("Enter the base and exponent: ");
  double base, exponent;
  scanf("%lf %lf", &base, &exponent);

  // A serene calculation of the exponential
  double exp = exponential(base, exponent);
  printf("Exponential: %.2lf\n", exp);

  // A tranquil prompt for a number to take the natural logarithm of
  printf("Enter a number to take the natural logarithm of: ");
  double number;
  scanf("%lf", &number);

  // A serene calculation of the natural logarithm
  double ln = natural_logarithm(number);
  printf("Natural logarithm: %.2lf\n", ln);

  // A tranquil prompt for a number to take the common logarithm of
  printf("Enter a number to take the common logarithm of: ");
  double number2;
  scanf("%lf", &number2);

  // A serene calculation of the common logarithm
  double log10 = common_logarithm(number2);
  printf("Common logarithm: %.2lf\n", log10);

  // A tranquil prompt for an angle to take the sine of
  printf("Enter an angle to take the sine of: ");
  double angle;
  scanf("%lf", &angle);

  // A serene calculation of the sine
  double sin_val = sine(angle);
  printf("Sine of the angle: %.2lf\n", sin_val);

  // A tranquil prompt for an angle to take the cosine of
  printf("Enter an angle to take the cosine of: ");
  double angle2;
  scanf("%lf", &angle2);

  // A serene calculation of the cosine
  double cos_val = cosine(angle2);
  printf("Cosine of the angle: %.2lf\n", cos_val);

  // A tranquil prompt for an angle to take the tangent of
  printf("Enter an angle to take the tangent of: ");
  double angle3;
  scanf("%lf", &angle3);

  // A serene calculation of the tangent
  double tan_val = tangent(angle3);
  printf("Tangent of the angle: %.2lf\n", tan_val);

  // A tranquil prompt for a number to take the inverse sine of
  printf("Enter a number to take the inverse sine of: ");
  double number3;
  scanf("%lf", &number3);

  // A serene calculation of the inverse sine
  double asin_val = inverse_sine(number3);
  printf("Inverse sine of the number: %.2lf\n", asin_val);

  // A tranquil prompt for a number to take the inverse cosine of
  printf("Enter a number to take the inverse cosine of: ");
  double number4;
  scanf("%lf", &number4);

  // A serene calculation of the inverse cosine
  double acos_val = inverse_cosine(number4);
  printf("Inverse cosine of the number: %.2lf\n", acos_val);

  // A tranquil prompt for a number to take the inverse tangent of
  printf("Enter a number to take the inverse tangent of: ");
  double number5;
  scanf("%lf", &number5);

  // A serene calculation of the inverse tangent
  double atan_val = inverse_tangent(number5);
  printf("Inverse tangent of the number: %.2lf\n", atan_val);

  // A tranquil farewell
  puts("Farewell, tranquil symphony of numbers");

  return 0;
}