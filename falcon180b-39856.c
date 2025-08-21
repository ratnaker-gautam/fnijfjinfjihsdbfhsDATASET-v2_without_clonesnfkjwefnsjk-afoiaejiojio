//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: portable
#include <stdio.h>

// Function to convert temperature from Celsius to Fahrenheit
double celsiusToFahrenheit(double celsius) {
    return (celsius * 1.8) + 32;
}

// Function to convert temperature from Fahrenheit to Celsius
double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32) / 1.8;
}

// Function to convert length from inches to centimeters
double inchesToCentimeters(double inches) {
    return inches * 2.54;
}

// Function to convert length from centimeters to inches
double centimetersToInches(double centimeters) {
    return centimeters / 2.54;
}

// Function to convert weight from pounds to kilograms
double poundsToKilograms(double pounds) {
    return pounds * 0.453592;
}

// Function to convert weight from kilograms to pounds
double kilogramsToPounds(double kilograms) {
    return kilograms / 0.453592;
}

// Function to convert volume from gallons to liters
double gallonsToLiters(double gallons) {
    return gallons * 3.78541;
}

// Function to convert volume from liters to gallons
double litersToGallons(double liters) {
    return liters / 3.78541;
}

int main() {
    // Example usage of the conversion functions
    double celsius = 25.0;
    double fahrenheit = celsiusToFahrenheit(celsius);
    double inches = 12.0;
    double centimeters = inchesToCentimeters(inches);
    double pounds = 10.0;
    double kilograms = poundsToKilograms(pounds);
    double gallons = 2.0;
    double liters = gallonsToLiters(gallons);

    printf("%.2f degrees Celsius is %.2f degrees Fahrenheit.\n", celsius, fahrenheit);
    printf("%.2f inches is %.2f centimeters.\n", inches, centimeters);
    printf("%.2f pounds is %.2f kilograms.\n", pounds, kilograms);
    printf("%.2f gallons is %.2f liters.\n", gallons, liters);

    return 0;
}