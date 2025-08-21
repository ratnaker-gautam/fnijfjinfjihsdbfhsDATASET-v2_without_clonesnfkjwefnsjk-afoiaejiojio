//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define the unit conversion constants
const double PI = 3.14159;
const double INV_PI = 1 / PI;
const double DEG_TO_RAD = PI / 180;
const double RAD_TO_DEG = 180 / PI;

// Define the unit conversion functions
double deg_to_rad(double degrees) {
  return degrees * DEG_TO_RAD;
}

double rad_to_deg(double radians) {
  return radians * RAD_TO_DEG;
}

double m_to_km(double meters) {
  return meters * 1000;
}

double km_to_m(double kilometers) {
  return kilometers / 1000;
}

double m_to_ft(double meters) {
  return meters * 3.28084;
}

double ft_to_m(double feet) {
  return feet / 3.28084;
}

double m_to_in(double meters) {
  return meters * 39.37008;
}

double in_to_m(double inches) {
  return inches / 39.37008;
}

// Define the main function
int main() {
  double degrees, radians, meters, kilometers, feet, inches;

  // Convert degrees to radians
  degrees = 30;
  radians = deg_to_rad(degrees);
  printf("30 degrees is equal to %f radians\n", radians);

  // Convert meters to kilometers
  meters = 1000;
  kilometers = m_to_km(meters);
  printf("1000 meters is equal to %f kilometers\n", kilometers);

  // Convert feet to meters
  feet = 3000;
  meters = ft_to_m(feet);
  printf("3000 feet is equal to %f meters\n", meters);

  // Convert inches to meters
  inches = 25;
  meters = in_to_m(inches);
  printf("25 inches is equal to %f meters\n", meters);

  return 0;
}