//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: thoughtful
#include <stdio.h>
#include <math.h>

void UnitConverter(float value, int fromUnit, int toUnit) {
  float conversionFactor = 0.0f;
  switch (fromUnit) {
    case 0:
      conversionFactor = 1.0f;
      break;
    case 1:
      conversionFactor = 2.2046f;
      break;
    case 2:
      conversionFactor = 2.2626f;
      break;
    case 3:
      conversionFactor = 1.6021f;
      break;
    default:
      printf("Invalid unit conversion.\n");
      return;
  }

  switch (toUnit) {
    case 0:
      conversionFactor = 1.0f;
      break;
    case 1:
      conversionFactor = 0.45359f;
      break;
    case 2:
      conversionFactor = 0.45359f;
      break;
    case 3:
      conversionFactor = 0.62262f;
      break;
    default:
      printf("Invalid unit conversion.\n");
      return;
  }

  float convertedValue = value * conversionFactor;
  printf("%f %s converted to %f %s is %f.\n", value, fromUnit, toUnit, convertedValue);
}

int main() {
  UnitConverter(10, 1, 0);
  UnitConverter(20, 2, 3);
  UnitConverter(30, 3, 1);
  return 0;
}