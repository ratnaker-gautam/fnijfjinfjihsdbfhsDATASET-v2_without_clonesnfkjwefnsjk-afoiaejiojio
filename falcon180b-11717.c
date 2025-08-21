//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

int main() {
    char choice;
    double value, result;
    printf("Welcome to the Unit Converter!\n");
    printf("What unit would you like to convert from?\n");
    printf("A. Length\nB. Weight\nC. Temperature\nD. Volume\n");
    scanf("%c", &choice);
    printf("What is the value you would like to convert?\n");
    scanf("%lf", &value);
    switch (choice) {
        case 'A':
            printf("What is the original unit of measurement?\n");
            scanf("%s", &value);
            printf("What unit would you like to convert to?\n");
            scanf("%s", &value);
            if (strcmp(value, "meters") == 0) {
                result = value * 3.28084;
                printf("%lf meters is equal to %lf feet.\n", value, result);
            } else if (strcmp(value, "feet") == 0) {
                result = value / 3.28084;
                printf("%lf feet is equal to %lf meters.\n", value, result);
            } else {
                printf("Invalid unit of measurement.\n");
            }
            break;
        case 'B':
            printf("What is the original unit of measurement?\n");
            scanf("%s", &value);
            printf("What unit would you like to convert to?\n");
            scanf("%s", &value);
            if (strcmp(value, "pounds") == 0) {
                result = value * 0.453592;
                printf("%lf pounds is equal to %lf kilograms.\n", value, result);
            } else if (strcmp(value, "kilograms") == 0) {
                result = value / 0.453592;
                printf("%lf kilograms is equal to %lf pounds.\n", value, result);
            } else {
                printf("Invalid unit of measurement.\n");
            }
            break;
        case 'C':
            printf("What is the original unit of measurement?\n");
            scanf("%s", &value);
            printf("What unit would you like to convert to?\n");
            scanf("%s", &value);
            if (strcmp(value, "Celsius") == 0) {
                result = (value * 9/5) + 32;
                printf("%lf Celsius is equal to %lf Fahrenheit.\n", value, result);
            } else if (strcmp(value, "Fahrenheit") == 0) {
                result = (value - 32) * 5/9;
                printf("%lf Fahrenheit is equal to %lf Celsius.\n", value, result);
            } else {
                printf("Invalid unit of measurement.\n");
            }
            break;
        case 'D':
            printf("What is the original unit of measurement?\n");
            scanf("%s", &value);
            printf("What unit would you like to convert to?\n");
            scanf("%s", &value);
            if (strcmp(value, "liters") == 0) {
                result = value * 0.264172;
                printf("%lf liters is equal to %lf gallons.\n", value, result);
            } else if (strcmp(value, "gallons") == 0) {
                result = value / 0.264172;
                printf("%lf gallons is equal to %lf liters.\n", value, result);
            } else {
                printf("Invalid unit of measurement.\n");
            }
            break;
        default:
            printf("Invalid choice.\n");
    }
    return 0;
}