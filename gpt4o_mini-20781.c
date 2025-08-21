//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: medieval
#include <stdio.h>
#include <math.h>

void dispense_instructions() {
    printf("Hark, noble scholar! Thou art about to wield a mystical calculator of scientific powers.\n");
    printf("Enter thy commands, and await the results of thine calculations. Pray, choose a deed:\n");
    printf("1. Summon Addition\n");
    printf("2. Command Subtraction\n");
    printf("3. Enchant With Multiplication\n");
    printf("4. Wield Division\n");
    printf("5. Invoke Power (Exponentiation)\n");
    printf("6. Seek the Square Root\n");
    printf("7. Conjure Sine\n");
    printf("8. Conjure Cosine\n");
    printf("9. Conjure Tangent\n");
    printf("0. Withdraw from the magical realm of calculations\n");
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
        printf("Alas! Thou canst not divide by zero.\n");
        return NAN;  // returns 'not a number'
    }
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double a) {
    if(a < 0) {
        printf("Beware! Thou hast invoked the square root of a nefarious number!\n");
        return NAN;  // returns 'not a number'
    }
    return sqrt(a);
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

int main() {
    double num1, num2, result;
    int operation;
    double angle;

    dispense_instructions();

    while (1) {
        printf("Pray, enter the number that aligns with your chosen art of calculation: ");
        scanf("%d", &operation);
        
        if (operation == 0) {
            printf("Farewell, brave scholar! May your calculations be forever accurate.\n");
            break;
        }

        if (operation >= 1 && operation <= 4) {
            printf("Present thy first number: ");
            scanf("%lf", &num1);
            printf("Present thy second number: ");
            scanf("%lf", &num2);
        } else if (operation == 5) {
            printf("Present thy base: ");
            scanf("%lf", &num1);
            printf("Present thy exponent: ");
            scanf("%lf", &num2);
        } else if (operation == 6) {
            printf("Present thy number for the mystical square root: ");
            scanf("%lf", &num1);
        } else if (operation >= 7 && operation <= 9) {
            printf("Present thy angle in radians: ");
            scanf("%lf", &angle);
        } else {
            printf("The number thou hast chosen is beyond my realm of understanding.\n");
            continue;
        }

        switch (operation) {
            case 1:
                result = add(num1, num2);
                printf("The result of your summoning is: %.2lf\n", result);
                break;
            case 2:
                result = subtract(num1, num2);
                printf("The result of your subduction is: %.2lf\n", result);
                break;
            case 3:
                result = multiply(num1, num2);
                printf("The result of your multiplication is: %.2lf\n", result);
                break;
            case 4:
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("The result of your division is: %.2lf\n", result);
                }
                break;
            case 5:
                result = power(num1, num2);
                printf("The result of raising %lf to the power of %lf is: %.2lf\n", num1, num2, result);
                break;
            case 6:
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("The square root of your number is: %.2lf\n", result);
                }
                break;
            case 7:
                result = sine(angle);
                printf("The sine of your angle is: %.2lf\n", result);
                break;
            case 8:
                result = cosine(angle);
                printf("The cosine of your angle is: %.2lf\n", result);
                break;
            case 9:
                result = tangent(angle);
                printf("The tangent of your angle is: %.2lf\n", result);
                break;
            default:
                printf("This command dost not exist in the realm of calculations.\n");
        }
    }

    return 0;
}