//Falcon2-11B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Get the user's name
    char name[50];
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);

    // Greet the user
    printf("Hello, %s!\n", name);

    // Get the user's age
    int age;
    printf("How old are you? ");
    scanf("%d", &age);

    // Check if the user is old enough to drive
    if (age >= 16)
    {
        printf("Congratulations, you can drive!\n");
    }
    else
    {
        printf("Sorry, you're not old enough to drive.\n");
    }

    // Get the user's weight
    float weight;
    printf("How much do you weigh? ");
    scanf("%f", &weight);

    // Calculate the user's BMI
    float bmi = weight / (pow(age, 2));

    // Check if the user is overweight
    if (bmi > 25.0)
    {
        printf("You are overweight.\n");
    }
    else
    {
        printf("You are not overweight.\n");
    }

    // Get the user's income
    float income;
    printf("What is your annual income? ");
    scanf("%f", &income);

    // Check if the user is rich
    if (income > 50000)
    {
        printf("Congratulations, you are rich!\n");
    }
    else
    {
        printf("Sorry, you are not rich.\n");
    }

    return 0;
}