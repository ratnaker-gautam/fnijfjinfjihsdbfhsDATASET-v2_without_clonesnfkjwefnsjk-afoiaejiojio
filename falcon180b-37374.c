//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: Cyberpunk
#include <stdio.h>

#define PI 3.14159

// Function to convert length from meters to feet
float metersToFeet(float meters) {
    return meters * 3.28084;
}

// Function to convert length from feet to meters
float feetToMeters(float feet) {
    return feet / 3.28084;
}

// Function to convert temperature from Celsius to Fahrenheit
float celsiusToFahrenheit(float celsius) {
    return celsius * (9.0 / 5.0) + 32;
}

// Function to convert temperature from Fahrenheit to Celsius
float fahrenheitToCelsius(float fahrenheit) {
    return (fahrenheit - 32) * (5.0 / 9.0);
}

// Function to convert weight from kilograms to pounds
float kilogramsToPounds(float kilograms) {
    return kilograms * 2.20462;
}

// Function to convert weight from pounds to kilograms
float poundsToKilograms(float pounds) {
    return pounds / 2.20462;
}

// Function to convert volume from liters to gallons
float litersToGallons(float liters) {
    return liters * 0.264172;
}

// Function to convert volume from gallons to liters
float gallonsToLiters(float gallons) {
    return gallons / 0.264172;
}

int main() {
    float length = 5.0;
    float temperature = 20.0;
    float weight = 70.0;
    float volume = 3.78541;

    printf("Length conversions:\n");
    printf("%.2f meters = %.2f feet\n", length, metersToFeet(length));
    printf("%.2f feet = %.2f meters\n", length, feetToMeters(length));

    printf("\nTemperature conversions:\n");
    printf("%.2f Celsius = %.2f Fahrenheit\n", temperature, celsiusToFahrenheit(temperature));
    printf("%.2f Fahrenheit = %.2f Celsius\n", temperature, fahrenheitToCelsius(temperature));

    printf("\nWeight conversions:\n");
    printf("%.2f kilograms = %.2f pounds\n", weight, kilogramsToPounds(weight));
    printf("%.2f pounds = %.2f kilograms\n", weight, poundsToKilograms(weight));

    printf("\nVolume conversions:\n");
    printf("%.2f liters = %.2f gallons\n", volume, litersToGallons(volume));
    printf("%.2f gallons = %.2f liters\n", volume, gallonsToLiters(volume));

    return 0;
}