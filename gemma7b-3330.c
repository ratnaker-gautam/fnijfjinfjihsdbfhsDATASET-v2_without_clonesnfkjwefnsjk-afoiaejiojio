//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: scalable
#include <stdio.h>
#include <math.h>

#define MAX_CONVERTIONS 10

typedef struct Conversion {
  char from_unit;
  char to_unit;
  double conversion_factor;
} Conversion;

Conversion conversions[MAX_CONVERTIONS] = {
  {'kg', 'g', 1000.0},
  {'L', 'ml', 1000.0},
  {'km', 'm', 1000.0},
  {'h', 'min', 60.0},
  {'min', 's', 60.0},
  {'°C', '°F', (double)1.8 + 32.0},
  {'$', '€', 0.98},
  {'£', '€', 0.84},
  {'€', 'CHF', 1.21},
  {'CHF', 'USD', 0.94}
};

double convert_unit(char from_unit, char to_unit, double value) {
  for (int i = 0; i < MAX_CONVERTIONS; i++) {
    if (conversions[i].from_unit == from_unit && conversions[i].to_unit == to_unit) {
      return value * conversions[i].conversion_factor;
    }
  }

  return -1.0; // Error
}

int main() {
  double weight = convert_unit('kg', 'g', 50.0);
  printf("%f grams", weight);

  double volume = convert_unit('L', 'ml', 10.0);
  printf("%f millilitres", volume);

  double distance = convert_unit('km', 'm', 20.0);
  printf("%f meters", distance);

  double time = convert_unit('h', 'min', 3.0);
  printf("%f minutes", time);

  double temperature = convert_unit('°C', '°F', 20.0);
  printf("%f degrees Fahrenheit", temperature);

  double currency = convert_unit('$', '€', 100.0);
  printf("%f euros", currency);

  return 0;
}