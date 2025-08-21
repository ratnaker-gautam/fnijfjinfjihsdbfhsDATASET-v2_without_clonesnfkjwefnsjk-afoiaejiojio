//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <math.h>

int main() {
    float x, y, z;
    int choice;
    printf("Welcome to the Math Exercise Program!\n");
    printf("Please choose an exercise:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Absolute value\n");
    printf("8. Logarithm\n");
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            printf("Enter two numbers:\n");
            scanf("%f %f", &x, &y);
            printf("The sum is %.2f\n", x+y);
            break;
        case 2:
            printf("Enter two numbers:\n");
            scanf("%f %f", &x, &y);
            printf("The difference is %.2f\n", x-y);
            break;
        case 3:
            printf("Enter two numbers:\n");
            scanf("%f %f", &x, &y);
            printf("The product is %.2f\n", x*y);
            break;
        case 4:
            printf("Enter two numbers:\n");
            scanf("%f %f", &x, &y);
            if(y == 0) {
                printf("Cannot divide by zero\n");
            } else {
                printf("The quotient is %.2f\n", x/y);
            }
            break;
        case 5:
            printf("Enter a number:\n");
            scanf("%f", &x);
            printf("The square root is %.2f\n", sqrt(x));
            break;
        case 6:
            printf("Enter a number and an exponent:\n");
            scanf("%f %d", &x, &y);
            printf("The result is %.2f\n", pow(x, y));
            break;
        case 7:
            printf("Enter a number:\n");
            scanf("%f", &x);
            printf("The absolute value is %.2f\n", fabs(x));
            break;
        case 8:
            printf("Enter a number:\n");
            scanf("%f", &x);
            printf("The logarithm is %.2f\n", log(x));
            break;
        default:
            printf("Invalid choice\n");
    }
    return 0;
}