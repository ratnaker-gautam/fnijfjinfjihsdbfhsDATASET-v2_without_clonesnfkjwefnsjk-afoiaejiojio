//Code Llama-13B DATASET v1.0 Category: Unit converter ; Style: Ken Thompson
// A unique C Unit converter example program in a Ken Thompson style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to store the unit conversion data
struct conversion {
    char from[32];
    char to[32];
    double factor;
};

// Define an array of conversion data
struct conversion conversions[] = {
    {"m", "ft", 3.2808399},
    {"m", "km", 0.001},
    {"km", "m", 1000},
    {"ft", "m", 0.3048},
    {"ft", "km", 0.0003048},
    {"km", "ft", 3280.84},
};

// Define a function to convert between units
double convert(char *from, char *to, double value) {
    for (int i = 0; i < sizeof(conversions) / sizeof(struct conversion); i++) {
        if (strcmp(from, conversions[i].from) == 0 && strcmp(to, conversions[i].to) == 0) {
            return value * conversions[i].factor;
        }
    }
    return 0.0;
}

// Define a function to display the conversion data
void display_conversions(void) {
    for (int i = 0; i < sizeof(conversions) / sizeof(struct conversion); i++) {
        printf("%s = %s x %f\n", conversions[i].from, conversions[i].to, conversions[i].factor);
    }
}

// Define the main function
int main(void) {
    // Display the conversion data
    display_conversions();

    // Convert between units
    double value = convert("m", "ft", 100);
    printf("100 m = %f ft\n", value);

    return 0;
}