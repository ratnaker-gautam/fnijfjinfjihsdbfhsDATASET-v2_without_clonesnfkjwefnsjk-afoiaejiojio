//Code Llama-13B DATASET v1.0 Category: Unit converter ; Style: careful
// C Unit Converter Example Program

#include <stdio.h>

// Define the struct to represent a unit conversion
struct Unit {
  char name[10];
  double factor;
};

// Define the struct to represent a unit conversion
struct UnitConversion {
  struct Unit from;
  struct Unit to;
  double conversionFactor;
};

// Define the struct to represent a unit conversion result
struct UnitConversionResult {
  double value;
  struct Unit to;
};

// Function to perform a unit conversion
struct UnitConversionResult convertUnit(struct UnitConversion conversion, double value) {
  return (struct UnitConversionResult) {
    .value = value * conversion.conversionFactor,
    .to = conversion.to
  };
}

// Function to print the unit conversion result
void printUnitConversionResult(struct UnitConversionResult result) {
  printf("%.2f %s = %.2f %s\n", result.value, result.to.name, result.value * result.to.factor, result.to.name);
}

// Main function
int main() {
  // Define the unit conversions
  struct UnitConversion conversions[] = {
    {
      .from = { "meter", 1.0 },
      .to = { "kilometer", 1000.0 },
      .conversionFactor = 0.001
    },
    {
      .from = { "liter", 1.0 },
      .to = { "milliliter", 1000.0 },
      .conversionFactor = 0.001
    },
    {
      .from = { "second", 1.0 },
      .to = { "minute", 60.0 },
      .conversionFactor = 1.0 / 60.0
    }
  };

  // Perform the unit conversions
  struct UnitConversionResult result1 = convertUnit(conversions[0], 1000.0);
  struct UnitConversionResult result2 = convertUnit(conversions[1], 1000.0);
  struct UnitConversionResult result3 = convertUnit(conversions[2], 60.0);

  // Print the unit conversion results
  printUnitConversionResult(result1);
  printUnitConversionResult(result2);
  printUnitConversionResult(result3);

  return 0;
}