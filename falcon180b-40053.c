//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: Cryptic
#include<stdio.h>
#include<math.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<limits.h>
#include<float.h>
#include<errno.h>
#include<stdbool.h>
#include<wchar.h>
#include<wctype.h>
#include<locale.h>
#include<fenv.h>
#include<complex.h>

//Function Prototypes
int main();
float celsius_to_fahrenheit(float);
float fahrenheit_to_celsius(float);

int main()
{
    float input_temperature,output_temperature;
    char choice;
    printf("Enter temperature in Celsius: ");
    scanf("%f",&input_temperature);
    printf("Enter your choice:\n1. Celsius to Fahrenheit\n2. Fahrenheit to Celsius\n");
    scanf(" %c",&choice);
    switch(choice)
    {
        case '1':
            output_temperature=celsius_to_fahrenheit(input_temperature);
            printf("%.2f Celsius is equal to %.2f Fahrenheit",input_temperature,output_temperature);
            break;
        case '2':
            output_temperature=fahrenheit_to_celsius(input_temperature);
            printf("%.2f Fahrenheit is equal to %.2f Celsius",input_temperature,output_temperature);
            break;
        default:
            printf("Invalid choice");
    }
    return 0;
}

float celsius_to_fahrenheit(float celsius)
{
    float fahrenheit;
    fahrenheit=(celsius*9/5)+32;
    return fahrenheit;
}

float fahrenheit_to_celsius(float fahrenheit)
{
    float celsius;
    celsius=(fahrenheit-32)*5/9;
    return celsius;
}