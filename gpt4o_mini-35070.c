//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUF_SIZE 256

void display_menu() {
    printf("📟 SciCalc: Engage! 🧮\n");
    printf("1. Add (+)\n");
    printf("2. Subtract (-)\n");
    printf("3. Multiply (*)\n");
    printf("4. Divide (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (√)\n");
    printf("7. Exit (E)\n");
    printf("🔧 Select an operation: ");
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
        printf("🚫 Division by zero not allowed!\n");
        return 0;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("🚫 Cannot compute square root of negative number!\n");
        return -1;
    }
    return sqrt(a);
}

void execute_operation(char choice) {
    double x, y, result;

    switch (choice) {
        case '1':
            printf("➕ Enter two numbers (a b): ");
            scanf("%lf %lf", &x, &y);
            result = add(x, y);
            printf("Result: %.2lf\n", result);
            break;
        case '2':
            printf("➖ Enter two numbers (a b): ");
            scanf("%lf %lf", &x, &y);
            result = subtract(x, y);
            printf("Result: %.2lf\n", result);
            break;
        case '3':
            printf("✖️ Enter two numbers (a b): ");
            scanf("%lf %lf", &x, &y);
            result = multiply(x, y);
            printf("Result: %.2lf\n", result);
            break;
        case '4':
            printf("➗ Enter two numbers (a b): ");
            scanf("%lf %lf", &x, &y);
            result = divide(x, y);
            if (y != 0) printf("Result: %.2lf\n", result);
            break;
        case '5':
            printf("⏫ Enter base and exponent (base exp): ");
            scanf("%lf %lf", &x, &y);
            result = power(x, y);
            printf("Result: %.2lf\n", result);
            break;
        case '6':
            printf("√ Enter number: ");
            scanf("%lf", &x);
            result = square_root(x);
            if (result != -1) printf("Result: %.2lf\n", result);
            break;
        default:
            printf("🚫 Invalid choice!\n");
    }
}

int main() {
    char op_choice[BUF_SIZE];
    do {
        display_menu();
        fgets(op_choice, BUF_SIZE, stdin);
        op_choice[0] = tolower(op_choice[0]);  // Normalize input
        
        if (op_choice[0] == '7' || op_choice[0] == 'e') {
            printf("👋 Exiting... Thank you for using SciCalc!\n");
            break;
        }

        execute_operation(op_choice[0]);
    } while (1);
    
    return 0;
}