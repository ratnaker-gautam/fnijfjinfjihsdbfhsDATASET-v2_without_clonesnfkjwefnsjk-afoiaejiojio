//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100

int main() {
    char input[MAX_LINE_LENGTH];
    char *token;
    float value;
    int choice;

    printf("Welcome to the Cheerful Unit Converter!\n");
    printf("Please enter the value you want to convert and the units you want to convert from and to:\n");
    printf("For example, '10 meters to feet'\n");
    fgets(input, MAX_LINE_LENGTH, stdin);

    token = strtok(input, " ");
    if (token == NULL) {
        printf("Invalid input. Please enter a value and units.\n");
        return 1;
    }

    value = atof(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid input. Please enter a value and units.\n");
        return 1;
    }

    while (isspace(token[0])) {
        token++;
    }

    if (strcasecmp(token, "meters") == 0) {
        choice = 1;
    } else if (strcasecmp(token, "feet") == 0) {
        choice = 2;
    } else if (strcasecmp(token, "kilometers") == 0) {
        choice = 3;
    } else if (strcasecmp(token, "miles") == 0) {
        choice = 4;
    } else {
        printf("Invalid units. Please enter meters, feet, kilometers, or miles.\n");
        return 1;
    }

    switch (choice) {
        case 1:
            printf("%.2f meters is equal to %.2f feet.\n", value, value * 3.28084);
            break;
        case 2:
            printf("%.2f feet is equal to %.2f meters.\n", value, value / 3.28084);
            break;
        case 3:
            printf("%.2f kilometers is equal to %.2f miles.\n", value, value * 0.621371);
            break;
        case 4:
            printf("%.2f miles is equal to %.2f kilometers.\n", value, value / 0.621371);
            break;
        default:
            printf("Invalid choice. Please enter a valid choice.\n");
            return 1;
    }

    return 0;
}