//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct Unit {
  char name[20];
  double conversionFactor;
} Unit;

Unit units[] = {
  {"Meter", 1.0},
  {"Centimeter", 0.01},
  {"Mile", 1.609},
  {"Yard", 0.9144},
  {"Pound", 0.45359},
  {"Gram", 1000.0},
  {"Ounce", 28.349},
  {"Ton", 907.185}
};

double convertUnit(double value, char fromUnit, char toUnit) {
  int i = 0;
  for (i = 0; i < 8; i++) {
    if (strcmp(units[i].name, fromUnit) == 0) {
      double factor = units[i].conversionFactor;
      break;
    }
  }

  for (i = 0; i < 8; i++) {
    if (strcmp(units[i].name, toUnit) == 0) {
      double factor = units[i].conversionFactor;
      return value * factor;
    }
  }

  return -1;
}

int main() {
  double value = 10.0;
  char fromUnit = 'M';
  char toUnit = 'Y';

  double result = convertUnit(value, fromUnit, toUnit);

  if (result != -1) {
    printf("%f %s is equal to %f %s.\n", value, fromUnit, result, toUnit);
  } else {
    printf("Error: Unit conversion failed.\n");
  }

  return 0;
}