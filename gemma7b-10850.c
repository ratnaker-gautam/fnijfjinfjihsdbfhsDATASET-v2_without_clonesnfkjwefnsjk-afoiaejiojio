//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char command[MAX_BUFFER_SIZE];
    char unit_from[MAX_BUFFER_SIZE];
    char unit_to[MAX_BUFFER_SIZE];
    float value;

    printf("Enter a command (add, subtract, multiply, divide): ");
    fgets(command, MAX_BUFFER_SIZE, stdin);

    printf("Enter the value: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    value = atof(buffer);

    printf("Enter the unit you are converting from: ");
    fgets(unit_from, MAX_BUFFER_SIZE, stdin);

    printf("Enter the unit you are converting to: ");
    fgets(unit_to, MAX_BUFFER_SIZE, stdin);

    unit_converter(value, unit_from, unit_to);

    return 0;
}

void unit_converter(float value, char *unit_from, char *unit_to)
{
    float conversion_factor;

    if (strcmp(unit_from, "kg") == 0 && strcmp(unit_to, "g") == 0)
    {
        conversion_factor = 1000;
    }
    else if (strcmp(unit_from, "g") == 0 && strcmp(unit_to, "kg") == 0)
    {
        conversion_factor = 0.001;
    }
    else if (strcmp(unit_from, "L") == 0 && strcmp(unit_to, "ml") == 0)
    {
        conversion_factor = 1000;
    }
    else if (strcmp(unit_from, "ml") == 0 && strcmp(unit_to, "L") == 0)
    {
        conversion_factor = 0.001;
    }
    else
    {
        printf("Invalid units.\n");
        return;
    }

    value *= conversion_factor;

    printf("The converted value is: %.2f %s.\n", value, unit_to);
}