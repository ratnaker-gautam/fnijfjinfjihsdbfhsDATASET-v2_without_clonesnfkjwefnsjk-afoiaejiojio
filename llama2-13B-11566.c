//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159
#define INF 1e99

// Function to convert units of measurement
void convert(double value, const char *from_unit, const char *to_unit) {
  double factor = 1;

  if (strcmp(from_unit, "m") == 0) {
    factor = 0.01; // meters to millimeters
  } else if (strcmp(from_unit, "cm") == 0) {
    factor = 0.01; // centimeters to millimeters
  } else if (strcmp(from_unit, "km") == 0) {
    factor = 1000; // kilometers to meters
  } else if (strcmp(from_unit, "mm") == 0) {
    factor = 0.001; // millimeters to meters
  } else if (strcmp(from_unit, "in") == 0) {
    factor = 0.0254; // inches to meters
  } else if (strcmp(from_unit, "ft") == 0) {
    factor = 0.3048; // feet to meters
  } else if (strcmp(from_unit, "yd") == 0) {
    factor = 0.9144; // yards to meters
  } else if (strcmp(from_unit, "mi") == 0) {
    factor = 1609.34; // miles to meters
  } else if (strcmp(from_unit, "gal") == 0) {
    factor = 0.001; // gallons to liters
  } else if (strcmp(from_unit, "lb") == 0) {
    factor = 0.001; // pounds to kilograms
  } else if (strcmp(from_unit, "oz") == 0) {
    factor = 0.0283; // ounces to grams
  } else if (strcmp(from_unit, "deg") == 0) {
    factor = PI / 180; // degrees to radians
  } else if (strcmp(from_unit, "rad") == 0) {
    factor = 1; // radians to degrees
  } else {
    printf("Invalid unit: %s\n", from_unit);
    return;
  }

  value *= factor;

  printf("Converted value: %f %s\n", value, to_unit);
}

int main() {
  double value = 10;
  char from_unit[] = "m";
  char to_unit[] = "ft";

  convert(value, from_unit, to_unit);

  return 0;
}