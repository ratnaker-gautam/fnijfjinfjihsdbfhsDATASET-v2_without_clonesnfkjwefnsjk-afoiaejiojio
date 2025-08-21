//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: artistic
// Unit Converter Symphony

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_COUNT 12

struct unit {
  const char *name;
  double factor;
};

struct unit units[] = {
  {"inch", 2.54},
  {"foot", 12 * 2.54},
  {"yard", 3 * 2.54},
  {"mile", 1760 * 2.54},
  {"centimeter", 0.01},
  {"meter", 100},
  {"kilometer", 100000},
  {"gram", 0.001},
  {"kilogram", 1000},
  {"ounce", 0.0283495},
  {"pound", 16 * 0.0283495},
  {"ton", 2000 * 0.0283495}
};

void print_units() {
  for (int i = 0; i < UNIT_COUNT; i++) {
    printf("%s: %f\n", units[i].name, units[i].factor);
  }
}

double convert(double value, int from_unit, int to_unit) {
  for (int i = 0; i < UNIT_COUNT; i++) {
    if (from_unit == units[i].name) {
      return value * units[i].factor / units[to_unit].factor;
    }
  }
  printf("Invalid unit combination!\n");
  return 0;
}

int main() {
  print_units();

  double value = 5;
  int from_unit = 3; // foot
  int to_unit = 2; // meter

  double result = convert(value, from_unit, to_unit);
  printf("5 feet is equal to %f meters\n", result);

  return 0;
}