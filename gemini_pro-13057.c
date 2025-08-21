//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>

typedef enum {
  CELSIUS,
  FAHRENHEIT,
  KELVIN
} TemperatureUnit;

typedef struct {
  double value;
  TemperatureUnit unit;
} Temperature;

Temperature createTemperature(double value, TemperatureUnit unit) {
  Temperature temperature;
  temperature.value = value;
  temperature.unit = unit;
  return temperature;
}

Temperature convertTemperature(Temperature temperature, TemperatureUnit targetUnit) {
  double convertedValue;
  switch (temperature.unit) {
    case CELSIUS:
      switch (targetUnit) {
        case CELSIUS:
          convertedValue = temperature.value;
          break;
        case FAHRENHEIT:
          convertedValue = temperature.value * 9 / 5 + 32;
          break;
        case KELVIN:
          convertedValue = temperature.value + 273.15;
          break;
      }
      break;
    case FAHRENHEIT:
      switch (targetUnit) {
        case CELSIUS:
          convertedValue = (temperature.value - 32) * 5 / 9;
          break;
        case FAHRENHEIT:
          convertedValue = temperature.value;
          break;
        case KELVIN:
          convertedValue = (temperature.value + 459.67) * 5 / 9;
          break;
      }
      break;
    case KELVIN:
      switch (targetUnit) {
        case CELSIUS:
          convertedValue = temperature.value - 273.15;
          break;
        case FAHRENHEIT:
          convertedValue = (temperature.value * 9 / 5) - 459.67;
          break;
        case KELVIN:
          convertedValue = temperature.value;
          break;
      }
      break;
  }
  return createTemperature(convertedValue, targetUnit);
}

int main() {
  Temperature temperature1 = createTemperature(20.0, CELSIUS);
  Temperature temperature2 = convertTemperature(temperature1, FAHRENHEIT);
  Temperature temperature3 = convertTemperature(temperature2, KELVIN);

  printf("Temperature 1: %.2f°C\n", temperature1.value);
  printf("Temperature 2: %.2f°F\n", temperature2.value);
  printf("Temperature 3: %.2fK\n", temperature3.value);

  return 0;
}