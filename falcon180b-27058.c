//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: mind-bending
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<ctype.h>
#include<limits.h>
#include<locale.h>
#include<float.h>
#include<errno.h>
#include<setjmp.h>
#include<signal.h>
#include<assert.h>
#include<stdbool.h>
#include<tgmath.h>

#define PI 3.14159265358979323846

int main()
{
    char input[100];
    int choice;
    float celsius, fahrenheit;

    printf("Welcome to the Temperature Converter!\n");
    printf("Please enter the temperature you want to convert: ");
    scanf("%s", input);

    // Check if input is a valid number
    if (sscanf(input, "%f", &celsius)!= 1)
    {
        printf("Invalid input! Please enter a valid number.\n");
        return 0;
    }

    // Ask user for conversion choice
    printf("Please choose the conversion you want:\n1. Celsius to Fahrenheit\n2. Fahrenheit to Celsius\n");
    scanf("%d", &choice);

    // Convert Celsius to Fahrenheit
    if (choice == 1)
    {
        fahrenheit = (celsius * 9/5) + 32;
        printf("%.2f Celsius is equal to %.2f Fahrenheit.\n", celsius, fahrenheit);
    }

    // Convert Fahrenheit to Celsius
    else if (choice == 2)
    {
        celsius = (fahrenheit - 32) * 5/9;
        printf("%.2f Fahrenheit is equal to %.2f Celsius.\n", fahrenheit, celsius);
    }

    // Invalid choice
    else
    {
        printf("Invalid choice! Please choose either 1 or 2.\n");
    }

    return 0;
}