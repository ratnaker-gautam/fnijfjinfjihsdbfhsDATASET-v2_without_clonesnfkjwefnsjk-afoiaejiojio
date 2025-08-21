//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define MAX_CONVERT_UNITS 10

typedef struct Unit {
  char name[20];
  int base_units;
  double conversion_factor;
} Unit;

Unit units[MAX_CONVERT_UNITS] = {
  {"Meter", 1, 1.0},
  {"Centimeter", 10, 1.0},
  {"Millimeter", 100, 1.0},
  {"Gram", 1000, 1.0},
  {"Kilogram", 1000, 1.0},
  {"Pound", 2000, 0.45359},
  {"Ounce", 2000, 0.03527},
  {"Liter", 1000, 1.0},
  {"Cubic Centimeter", 1000, 1.0},
  {"Cubic Meter", 1000, 1.0}
};

double convert_units(double value, char *from_unit, char *to_unit) {
  int i = 0;
  for (; i < MAX_CONVERT_UNITS && strcmp(units[i].name, from_unit) != 0; i++) {}
  if (i == MAX_CONVERT_UNITS) {
    return -1;
  }

  i = 0;
  for (; i < MAX_CONVERT_UNITS && strcmp(units[i].name, to_unit) != 0; i++) {}
  if (i == MAX_CONVERT_UNITS) {
    return -1;
  }

  return value * units[i].conversion_factor * units[i].base_units / units[i].base_units;
}

int main() {
  double value = 10.0;
  char *from_unit = "Meter";
  char *to_unit = "Centimeter";

  double result = convert_units(value, from_unit, to_unit);

  if (result != -1) {
    printf("%f %s is equal to %f %s\n", value, from_unit, result, to_unit);
  } else {
    printf("Error converting units\n");
  }

  return 0;
}