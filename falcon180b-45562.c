//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int i, j, n;
    double x, y, z;
    int choice;
    char again;

    printf("Welcome to the Arithmetic Program!\n");
    printf("Please choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Random number generator\n");
    printf("8. Exit\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &x, &y);
            printf("%.2lf + %.2lf = %.2lf\n", x, y, x + y);
            break;
        case 2:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &x, &y);
            printf("%.2lf - %.2lf = %.2lf\n", x, y, x - y);
            break;
        case 3:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &x, &y);
            printf("%.2lf * %.2lf = %.2lf\n", x, y, x * y);
            break;
        case 4:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &x, &y);
            if(y == 0) {
                printf("Error! Division by zero.\n");
            } else {
                printf("%.2lf / %.2lf = %.2lf\n", x, y, x / y);
            }
            break;
        case 5:
            printf("Enter a number:\n");
            scanf("%lf", &x);
            printf("Square root of %.2lf = %.2lf\n", x, sqrt(x));
            break;
        case 6:
            printf("Enter a number and an exponent:\n");
            scanf("%lf %d", &x, &n);
            printf("%.2lf raised to the power %d = %.2lf\n", x, n, pow(x, n));
            break;
        case 7:
            srand(time(0));
            printf("Enter the number of random numbers you want to generate:\n");
            scanf("%d", &n);
            for(i = 0; i < n; i++) {
                printf("Random number %d: %d\n", i+1, rand() % 100);
            }
            break;
        case 8:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
    }

    printf("Do you want to continue? (y/n): ");
    scanf(" %c", &again);

    if(again == 'y' || again == 'Y') {
        main();
    } else {
        exit(0);
    }

    return 0;
}