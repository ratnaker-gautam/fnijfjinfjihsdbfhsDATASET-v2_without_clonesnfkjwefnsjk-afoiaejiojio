//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: surprised
#include <stdio.h>
#include <math.h>

int main() {
    double x, y;
    int choice;
    printf("Welcome to the Math Exercise Program!\n");
    printf("Please choose an exercise:\n");
    printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Exponentiation\n6. Square Root\n");
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            printf("Enter two numbers to add: ");
            scanf("%lf %lf", &x, &y);
            printf("The sum is: %lf\n", x + y);
            break;
        case 2:
            printf("Enter two numbers to subtract: ");
            scanf("%lf %lf", &x, &y);
            printf("The difference is: %lf\n", x - y);
            break;
        case 3:
            printf("Enter two numbers to multiply: ");
            scanf("%lf %lf", &x, &y);
            printf("The product is: %lf\n", x * y);
            break;
        case 4:
            printf("Enter two numbers to divide: ");
            scanf("%lf %lf", &x, &y);
            if(y == 0) {
                printf("Cannot divide by zero.\n");
            } else {
                printf("The quotient is: %lf\n", x / y);
            }
            break;
        case 5:
            printf("Enter a number and an exponent: ");
            scanf("%lf %d", &x, &y);
            printf("The result is: %lf\n", pow(x, y));
            break;
        case 6:
            printf("Enter a number to find the square root of: ");
            scanf("%lf", &x);
            printf("The square root is: %lf\n", sqrt(x));
            break;
        default:
            printf("Invalid choice.\n");
    }
    return 0;
}