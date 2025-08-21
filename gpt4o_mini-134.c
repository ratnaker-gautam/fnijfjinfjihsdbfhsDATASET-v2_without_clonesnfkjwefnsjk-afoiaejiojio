//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: funny
#include <stdio.h>
#include <math.h>

// A function to display the menu
void showMenu() {
    printf("===================================\n");
    printf("Welcome to the Galactic Calculator!\n");
    printf("Calculate your way to the stars!\n");
    printf("===================================\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power (x^y)\n");
    printf("7. Cosine\n");
    printf("8. Sine\n");
    printf("9. Tangent\n");
    printf("0. Exit (Turn off the rocket)\n");
    printf("===================================\n");
}

// A function to add two numbers. Because who doesn't love addition?
float add(float a, float b) {
    return a + b;
}

// A function to subtract numbers --> taking away your worries!
float subtract(float a, float b) {
    return a - b;
}

// A function to multiply, because we all love the power of multiplication!
float multiply(float a, float b) {
    return a * b;
}

// A function for division, where we share our troubles equally!
float divide(float a, float b) {
    if (b == 0) {
        printf("Uh-oh! Division by zero! That’s a black hole!\n");
        return 0; // Let's avoid the black hole!
    }
    return a / b;
}

// Function to calculate the square root
float squareRoot(float a) {
    if (a < 0) {
        printf("Negative numbers and square roots are like dark matter – we can't see them!\n");
        return 0; // Running away from negative roots
    }
    return sqrt(a);
}

// Function to calculate power
float power(float base, float exponent) {
    return pow(base, exponent);
}

// A function to compute cosine
float cosine(float angle) {
    return cos(angle * (M_PI / 180)); // Convert angle to radians
}

// A function to compute sine
float sine(float angle) {
    return sin(angle * (M_PI / 180)); // Convert angle to radians
}

// A function to compute tangent
float tangent(float angle) {
    return tan(angle * (M_PI / 180)); // Convert angle to radians
}

int main() {
    int choice;
    float num1, num2;

    do {
        showMenu();
        printf("Enter your choice (0-9): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for flying with Galactic Calculator! See you next time!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                printf("The sum of %.2f and %.2f is: %.2f\n", num1, num2, add(num1, num2));
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                printf("The difference between %.2f and %.2f is: %.2f\n", num1, num2, subtract(num1, num2));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                printf("The product of %.2f and %.2f is: %.2f\n", num1, num2, multiply(num1, num2));
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                printf("The division of %.2f by %.2f gives us: %.2f\n", num1, num2, divide(num1, num2));
                break;
            case 5:
                printf("Enter a number: ");
                scanf("%f", &num1);
                printf("The square root of %.2f is: %.2f\n", num1, squareRoot(num1));
                break;
            case 6:
                printf("Enter base and exponent: ");
                scanf("%f %f", &num1, &num2);
                printf("%.2f raised to the power of %.2f is: %.2f\n", num1, num2, power(num1, num2));
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                printf("The cosine of %.2f degrees is: %.2f\n", num1, cosine(num1));
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                printf("The sine of %.2f degrees is: %.2f\n", num1, sine(num1));
                break;
            case 9:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                printf("The tangent of %.2f degrees is: %.2f\n", num1, tangent(num1));
                break;
            default:
                printf("That's not a valid option! Even robots have more intelligence than that!\n");
                break;
        }
        printf("\n");
    } while (1);

    return 0; 
}