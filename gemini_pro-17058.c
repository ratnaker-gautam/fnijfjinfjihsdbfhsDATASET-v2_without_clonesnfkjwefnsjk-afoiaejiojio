//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// **ELECTRICITY**
float volts_to_amps(float volts, float resistance) { return volts / resistance; }
float amps_to_volts(float amps, float resistance) { return amps * resistance; }
float watts_to_amps(float watts, float voltage) { return watts / voltage; }
float amps_to_watts(float amps, float voltage) { return amps * voltage; }

// **TEMPERATURE**
float celsius_to_fahrenheit(float celsius) { return ((celsius * 9) / 5) + 32; }
float fahrenheit_to_celsius(float fahrenheit) { return ((fahrenheit - 32) * 5) / 9; }
float kelvin_to_celsius(float kelvin) { return kelvin - 273.15; }
float celsius_to_kelvin(float celsius) { return celsius + 273.15; }

// **LENGTH**
float meters_to_feet(float meters) { return meters * 3.28084; }
float feet_to_meters(float feet) { return feet / 3.28084; }
float centimeters_to_inches(float centimeters) { return centimeters / 2.54; }
float inches_to_centimeters(float inches) { return inches * 2.54; }

// **MASS**
float kilograms_to_pounds(float kilograms) { return kilograms * 2.20462; }
float pounds_to_kilograms(float pounds) { return pounds / 2.20462; }
float grams_to_ounces(float grams) { return grams / 28.3495; }
float ounces_to_grams(float ounces) { return ounces * 28.3495; }

int main() {
  // **ELECTRICITY**
  printf("Electrifying Conversions:\n");
  printf("10 volts to amps, with 5 ohms resistance: %.2f amps\n", volts_to_amps(10, 5));
  printf("2 amps to volts, with 10 ohms resistance: %.2f volts\n", amps_to_volts(2, 10));
  printf("100 watts to amps, with 220 volts: %.2f amps\n", watts_to_amps(100, 220));
  printf("5 amps to watts, with 12 volts: %.2f watts\n", amps_to_watts(5, 12));

  // **TEMPERATURE**
  printf("\nFeel the Heat Conversions:\n");
  printf("20°C to Fahrenheit: %.2f°F\n", celsius_to_fahrenheit(20));
  printf("75°F to Celsius: %.2f°C\n", fahrenheit_to_celsius(75));
  printf("300K to Celsius: %.2f°C\n", kelvin_to_celsius(300));
  printf("25°C to Kelvin: %.2fK\n", celsius_to_kelvin(25));

  // **LENGTH**
  printf("\nStretch or Shrink Conversions:\n");
  printf("5 meters to feet: %.2f feet\n", meters_to_feet(5));
  printf("10 feet to meters: %.2f meters\n", feet_to_meters(10));
  printf("20 centimeters to inches: %.2f inches\n", centimeters_to_inches(20));
  printf("15 inches to centimeters: %.2f centimeters\n", inches_to_centimeters(15));

  // **MASS**
  printf("\nHeavy Duty Conversions:\n");
  printf("10 kilograms to pounds: %.2f pounds\n", kilograms_to_pounds(10));
  printf("15 pounds to kilograms: %.2f kilograms\n", pounds_to_kilograms(15));
  printf("50 grams to ounces: %.2f ounces\n", grams_to_ounces(50));
  printf("20 ounces to grams: %.2f grams\n", ounces_to_grams(20));

  return 0;
}