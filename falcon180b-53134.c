//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: sophisticated
#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_LENGTH 100

int main() {
    char input[MAX_LINE_LENGTH];
    char buffer[MAX_LINE_LENGTH];
    double temperature;
    char unit[MAX_LINE_LENGTH];
    int len;
    int ret;

    // Prompt user for input
    printf("Enter temperature value and unit (e.g. 25C): ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Extract temperature value and unit
    len = strlen(input);
    strncpy(buffer, input, len - 1);
    buffer[len - 1] = '\0';
    strcpy(unit, input + len - 1);

    // Convert temperature to Celsius if necessary
    if (toupper(unit[0])!= 'C') {
        if (toupper(unit[0]) == 'F') {
            temperature = (5.0 / 9.0) * atof(buffer);
        } else if (toupper(unit[0]) == 'K') {
            temperature = atof(buffer) - 273.15;
        } else {
            printf("Invalid temperature unit: %s\n", unit);
            return 1;
        }
    } else {
        temperature = atof(buffer);
    }

    // Convert temperature to other units if necessary
    if (toupper(unit[0])!= 'C') {
        if (toupper(unit[0]) == 'F') {
            ret = fprintf(stdout, "%.2fC = %.2fF\n", temperature, (temperature * 9.0 / 5.0) + 32.0);
        } else if (toupper(unit[0]) == 'K') {
            ret = fprintf(stdout, "%.2fC = %.2fK\n", temperature, temperature + 273.15);
        } else {
            printf("Invalid temperature unit: %s\n", unit);
            return 1;
        }
    } else {
        ret = fprintf(stdout, "%.2fC = %.2fC\n", temperature, temperature);
    }

    if (ret <= 0) {
        printf("Error writing to standard output\n");
        return 1;
    }

    return 0;
}