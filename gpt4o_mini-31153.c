//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: medieval
#include <stdio.h>
#include <math.h>

void display_intro() {
    printf("======================================\n");
    printf("   Welcome, Wise Traveler of Numbers! \n");
    printf("   Behold the Scientific Calculator!  \n");
    printf("======================================\n");
}

void show_menu() {
    printf("Choose thy operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("0. Exit\n");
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
    if(b == 0) {
        printf("Alas! Division by zero is forbidden!\n");
        return NAN; // Not a Number
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if(a < 0) {
        printf("A dark abyss! The square root of a negative number is not defined in thy realm!\n");
        return NAN; // Not a Number
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert degrees to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert degrees to radians
}

void calculator() {
    int choice;
    double num1, num2;

    while (1) {
        show_menu();
        printf("Enter thy choice (0 to exit): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Farewell, brave soul! Until we meet again!\n");
            break;
        }

        if (choice >= 1 && choice <= 4) {
            printf("Enter the first number: ");
            scanf("%lf", &num1);
            printf("Enter the second number: ");
            scanf("%lf", &num2);
        } else if (choice >= 5 && choice <= 8) {
            printf("Enter the number: ");
            scanf("%lf", &num1);
            if (choice == 5) {
                printf("Enter the exponent: ");
                scanf("%lf", &num2);
            }
        }

        double result;

        switch (choice) {
            case 1:
                result = add(num1, num2);
                printf("The result of thy addition: %.2lf\n", result);
                break;
            case 2:
                result = subtract(num1, num2);
                printf("The result of thy subtraction: %.2lf\n", result);
                break;
            case 3:
                result = multiply(num1, num2);
                printf("The result of thy multiplication: %.2lf\n", result);
                break;
            case 4:
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("The result of thy division: %.2lf\n", result);
                }
                break;
            case 5:
                result = power(num1, num2);
                printf("The result of raising to power: %.2lf\n", result);
                break;
            case 6:
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("The result of thine square root: %.2lf\n", result);
                }
                break;
            case 7:
                result = sine(num1);
                printf("The sine of the angle: %.2lf\n", result);
                break;
            case 8:
                result = cosine(num1);
                printf("The cosine of the angle: %.2lf\n", result);
                break;
            default:
                printf("Alas! A choice unrecognized.\n");
        }
    }
}

int main() {
    display_intro();
    calculator();
    return 0;
}