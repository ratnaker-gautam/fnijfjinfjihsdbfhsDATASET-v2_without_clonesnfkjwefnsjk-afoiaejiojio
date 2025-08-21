//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT 100
#define RESULT_BUFFER 50

void display_menu() {
    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sin\n");
    printf("8. Cos\n");
    printf("9. Tan\n");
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
    if (b == 0) {
        printf("Error: Division by zero\n");
        return NAN; // Return Not-a-Number
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double number) {
    if (number < 0) {
        printf("Error: Square root of negative number\n");
        return NAN; // Return Not-a-Number
    }
    return sqrt(number);
}

double sine(double angle) {
    return sin(angle);
}

double cosine(double angle) {
    return cos(angle);
}

double tangent(double angle) {
    return tan(angle);
}

void clear_input_buffer() {
    while (getchar() != '\n'); // clear input
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        display_menu();
        printf("Select an operation: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a valid option.\n");
            clear_input_buffer(); // Clear invalid input
            continue;
        }
        
        if (choice == 0) {
            printf("Exiting...\n");
            break;
        }

        if (choice >= 1 && choice <= 4) {
            printf("Enter first number: ");
            if (scanf("%lf", &num1) != 1) {
                printf("Invalid input. Please enter a valid number.\n");
                clear_input_buffer();
                continue;
            }
            printf("Enter second number: ");
            if (scanf("%lf", &num2) != 1) {
                printf("Invalid input. Please enter a valid number.\n");
                clear_input_buffer();
                continue;
            }
        } else if (choice >= 5 && choice <= 9) {
            printf("Enter angle (in radians or enter number for other operations): ");
            if (scanf("%lf", &num1) != 1) {
                printf("Invalid input. Please enter a valid number.\n");
                clear_input_buffer();
                continue;
            }
            if (choice == 5) {
                printf("Enter exponent: ");
                if (scanf("%lf", &num2) != 1) {
                    printf("Invalid input. Please enter a valid number.\n");
                    clear_input_buffer();
                    continue;
                }
            }
        } else {
            printf("Invalid choice, please select again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 5:
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7:
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            default:
                printf("Error: Invalid choice\n");
                break;
        }
    }

    return 0;
}