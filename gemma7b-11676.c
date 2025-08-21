//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void displayMenu() {
    printf("\nWelcome to the Scientific Calculator!\n");
    printf("_____________________\n");
    printf("1. Basic Calculations\n");
    printf("2. Trigonometry\n");
    printf("3. Logarithms\n");
    printf("4. Exponentiations\n");
    printf("5. Square Roots\n");
    printf("Please select an option: ");
}

int main() {
    char choice;
    float num1, num2;

    displayMenu();
    scanf(" %c", &choice);

    switch (choice) {
        case '1':
            printf("Enter two numbers: ");
            scanf(" %f %f", &num1, &num2);
            printf("The result is: %.2f\n", num1 + num2);
            break;
        case '2':
            printf("Enter two numbers: ");
            scanf(" %f %f", &num1, &num2);
            printf("The result is: %.2f\n", sin(num1) * num2);
            break;
        case '3':
            printf("Enter a number: ");
            scanf(" %f", &num1);
            printf("The result is: %.2f\n", log(num1));
            break;
        case '4':
            printf("Enter two numbers: ");
            scanf(" %f %f", &num1, &num2);
            printf("The result is: %.2f\n", pow(num1, num2));
            break;
        case '5':
            printf("Enter a number: ");
            scanf(" %f", &num1);
            printf("The result is: %.2f\n", sqrt(num1));
            break;
        default:
            printf("Invalid input.\n");
    }

    return 0;
}