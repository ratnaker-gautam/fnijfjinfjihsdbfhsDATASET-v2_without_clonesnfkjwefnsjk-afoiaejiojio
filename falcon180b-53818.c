//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define PI 3.14159265358979323846

// Function prototypes
double get_temperature(void);
void display_temperature(double temperature);

int main(void)
{
    double temperature;

    srand(time(NULL));

    for (;;)
    {
        temperature = get_temperature();
        display_temperature(temperature);
    }

    return EXIT_SUCCESS;
}

// Get the current temperature
double get_temperature(void)
{
    double temperature = rand() % 101;

    if (temperature < 0)
    {
        temperature = 0;
    }

    return temperature;
}

// Display the current temperature in a romantic way
void display_temperature(double temperature)
{
    if (temperature < 10)
    {
        printf("It's freezing outside! I wish you were here to keep me warm.\n");
    }
    else if (temperature < 20)
    {
        printf("It's chilly outside. I wish you were here to cuddle with me.\n");
    }
    else if (temperature < 30)
    {
        printf("It's a little warm outside. I wish you were here to share a cold drink with me.\n");
    }
    else
    {
        printf("It's hot outside! I wish you were here to enjoy the sun with me.\n");
    }

    printf("The current temperature is %.2f degrees Celsius.\n", temperature);
}