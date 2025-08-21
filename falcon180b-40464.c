//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double weight, height, bmi;

    printf("Welcome to the Fitness Tracker!\n");
    printf("Please choose an option:\n");
    printf("1. Calculate BMI\n");
    printf("2. Calculate ideal weight\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter your weight in kg:\n");
            scanf("%lf", &weight);
            printf("Enter your height in meters:\n");
            scanf("%lf", &height);

            bmi = weight / pow(height, 2);

            printf("Your BMI is: %.2lf\n", bmi);

            if(bmi < 18.5)
                printf("You are underweight.\n");
            else if(bmi >= 18.5 && bmi < 25)
                printf("You are of normal weight.\n");
            else if(bmi >= 25 && bmi < 30)
                printf("You are overweight.\n");
            else
                printf("You are obese.\n");

            break;

        case 2:
            printf("Enter your weight in kg:\n");
            scanf("%lf", &weight);
            printf("Enter your height in meters:\n");
            scanf("%lf", &height);

            bmi = weight / pow(height, 2);

            printf("Your ideal weight is: %.2lf kg\n", weight - bmi * pow(height, 2));

            break;

        case 3:
            printf("Thank you for using the Fitness Tracker!\n");
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}