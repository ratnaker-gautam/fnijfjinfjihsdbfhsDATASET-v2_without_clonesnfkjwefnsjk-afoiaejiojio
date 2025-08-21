//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: configurable
#include <stdio.h>
#include <math.h>

// Define the configurable unit converter function
void unit_converter(double value, char from_unit, char to_unit)
{
  double conversion_factor = 0;
  switch (from_unit)
  {
    case 'kg':
      switch (to_unit)
      {
        case 'g':
          conversion_factor = 1000;
          break;
        case 't':
          conversion_factor = 1000000;
          break;
      }
      break;
    case 'm':
      switch (to_unit)
      {
        case 'cm':
          conversion_factor = 100;
          break;
        case 'km':
          conversion_factor = 1000;
          break;
      }
      break;
  }

  if (conversion_factor != 0)
  {
    double converted_value = value * conversion_factor;
    printf("%f %s converted to %f %s is %f\n", value, from_unit, to_unit, converted_value);
  }
  else
  {
    printf("Conversion not possible.\n");
  }
}

int main()
{
  unit_converter(10, 'kg', 'g');
  unit_converter(2.5, 'm', 'cm');
  unit_converter(4, 't', 'kg');

  return 0;
}