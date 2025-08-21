//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("Welcome to the Medieval Scientific Calculator!\n");
    printf("Choose thy operation:\n");
    printf("1. Summon Addition\n");
    printf("2. Summon Subtraction\n");
    printf("3. Summon Multiplication\n");
    printf("4. Summon Division\n");
    printf("5. Summon Square Root\n");
    printf("6. Summon Power\n");
    printf("7. Summon Sine\n");
    printf("8. Summon Cosine\n");
    printf("9. Summon Tangent\n");
    printf("0. Exit\n");
    printf("By what magic shall we calculate? ");
}

double summonAddition(double a, double b) {
    return a + b;
}

double summonSubtraction(double a, double b) {
    return a - b;
}

double summonMultiplication(double a, double b) {
    return a * b;
}

double summonDivision(double a, double b) {
    if (b != 0) {
        return a / b;
    } else {
        printf("Behold! Thou canst not divide by zero!\n");
        return NAN; // Return Not-A-Number
    }
}

double summonSquareRoot(double a) {
    if (a < 0) {
        printf("Alas! Thou cannot summon the square root of a negative number!\n");
        return NAN;
    }
    return sqrt(a);
}

double summonPower(double base, double exponent) {
    return pow(base, exponent);
}

double summonSine(double angle) {
    return sin(angle);
}

double summonCosine(double angle) {
    return cos(angle);
}

double summonTangent(double angle) {
    return tan(angle);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Farewell, brave soul!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = summonAddition(num1, num2);
                printf("The result of addition is: %.2lf\n", result);
                break;

            case 2:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = summonSubtraction(num1, num2);
                printf("The result of subtraction is: %.2lf\n", result);
                break;

            case 3:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = summonMultiplication(num1, num2);
                printf("The result of multiplication is: %.2lf\n", result);
                break;

            case 4:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = summonDivision(num1, num2);
                if (!isnan(result)) {
                    printf("The result of division is: %.2lf\n", result);
                }
                break;

            case 5:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = summonSquareRoot(num1);
                if (!isnan(result)) {
                    printf("The square root is: %.2lf\n", result);
                }
                break;

            case 6:
                printf("Enter base: ");
                scanf("%lf", &num1);
                printf("Enter exponent: ");
                scanf("%lf", &num2);
                result = summonPower(num1, num2);
                printf("The result of power is: %.2lf\n", result);
                break;

            case 7:
                printf("Enter angle in radians: ");
                scanf("%lf", &num1);
                result = summonSine(num1);
                printf("The sine is: %.2lf\n", result);
                break;

            case 8:
                printf("Enter angle in radians: ");
                scanf("%lf", &num1);
                result = summonCosine(num1);
                printf("The cosine is: %.2lf\n", result);
                break;

            case 9:
                printf("Enter angle in radians: ");
                scanf("%lf", &num1);
                result = summonTangent(num1);
                printf("The tangent is: %.2lf\n", result);
                break;

            default:
                printf("Invalid choice! Choose wisely, brave soul!\n");
        }
    }
    return 0;
}