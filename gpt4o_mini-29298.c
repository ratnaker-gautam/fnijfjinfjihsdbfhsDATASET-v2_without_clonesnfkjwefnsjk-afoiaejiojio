//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayIntro();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double num);
void displayMenu();

int main() {
    displayIntro();
    
    char choice;
    double num1, num2;

    while (1) {
        displayMenu();
        printf("O Juliet, what operation dost thou wish? (Enter 'q' to quit): ");
        scanf(" %c", &choice);
        
        if (choice == 'q') {
            printf("A most pleasant farewell, till we meet again!\n");
            break;
        }

        if (choice >= '1' && choice <= '4') {
            printf("Enter thy first number: ");
            scanf("%lf", &num1);
            printf("Enter thy second number: ");
            scanf("%lf", &num2);
        } else if (choice == '5' || choice == '6') {
            printf("Enter the number, O beloved one: ");
            scanf("%lf", &num1);
        }

        switch (choice) {
            case '1':
                printf("The sum of thy numbers is: %.2lf\n", add(num1, num2));
                break;
            case '2':
                printf("The difference of thy numbers is: %.2lf\n", subtract(num1, num2));
                break;
            case '3':
                printf("The product of thy numbers is: %.2lf\n", multiply(num1, num2));
                break;
            case '4':
                if (num2 != 0) {
                    printf("The quotient of thy numbers is: %.2lf\n", divide(num1, num2));
                } else {
                    printf("Alas! Cannot divide by zero!\n");
                }
                break;
            case '5':
                printf("The result of thy power is: %.2lf\n", power(num1, num2));
                break;
            case '6':
                if (num1 >= 0) {
                    printf("The square root of thy number is: %.2lf\n", squareRoot(num1));
                } else {
                    printf("O cruel fate! Cannot take the square root of a negative number!\n");
                }
                break;
            default:
                printf("Alas! This choice dost not exist!\n");
                break;
        }
    }

    return 0;
}

void displayIntro() {
    printf("Welcome to the Calculating of Hearts! A rom-com of numbers,\n");
    printf("Where additions and subtractions doth intertwine in harmony,\n");
    printf("Let us embark on this journey, full of romance and calculations.\n\n");
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double num) {
    return sqrt(num);
}

void displayMenu() {
    printf("\n------Operations of Love------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
}