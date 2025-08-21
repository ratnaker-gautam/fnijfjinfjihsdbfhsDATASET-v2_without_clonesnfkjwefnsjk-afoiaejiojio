//GEMINI-pro DATASET v1.0 Category: Unit converter ; Style: Alan Turing
#include <stdio.h>

int main() {
    // From https://www.unitconverters.net/
    // 1 imperial gallon = 4.54609 litres
    // 1 imperial pint = 0.568261 litres
    // 1 imperial ounce = 0.028413 litres
    // 1 US gallon = 3.78541 litres
    // 1 US pint = 0.473176 litres
    // 1 US ounce = 0.0295735 litres

    // Create a function to convert imperial gallons to litres
    double imperial_gallons_to_litres(double imperial_gallons) {
        return imperial_gallons * 4.54609;
    }

    // Create a function to convert imperial pints to litres
    double imperial_pints_to_litres(double imperial_pints) {
        return imperial_pints * 0.568261;
    }

    // Create a function to convert imperial ounces to litres
    double imperial_ounces_to_litres(double imperial_ounces) {
        return imperial_ounces * 0.028413;
    }

    // Create a function to convert US gallons to litres
    double us_gallons_to_litres(double us_gallons) {
        return us_gallons * 3.78541;
    }

    // Create a function to convert US pints to litres
    double us_pints_to_litres(double us_pints) {
        return us_pints * 0.473176;
    }

    // Create a function to convert US ounces to litres
    double us_ounces_to_litres(double us_ounces) {
        return us_ounces * 0.0295735;
    }

    // Get the user's input
    printf("Enter the value you want to convert: ");
    double value;
    scanf("%lf", &value);

    printf("Enter the unit of the value you want to convert: ");
    char unit[10];
    scanf("%s", unit);

    // Convert the value to litres
    double litres;
    if (strcmp(unit, "imperial gallons") == 0) {
        litres = imperial_gallons_to_litres(value);
    } else if (strcmp(unit, "imperial pints") == 0) {
        litres = imperial_pints_to_litres(value);
    } else if (strcmp(unit, "imperial ounces") == 0) {
        litres = imperial_ounces_to_litres(value);
    } else if (strcmp(unit, "us gallons") == 0) {
        litres = us_gallons_to_litres(value);
    } else if (strcmp(unit, "us pints") == 0) {
        litres = us_pints_to_litres(value);
    } else if (strcmp(unit, "us ounces") == 0) {
        litres = us_ounces_to_litres(value);
    } else {
        printf("Invalid unit\n");
        return 1;
    }

    // Print the result
    printf("%lf %s is equal to %lf litres\n", value, unit, litres);

    return 0;
}