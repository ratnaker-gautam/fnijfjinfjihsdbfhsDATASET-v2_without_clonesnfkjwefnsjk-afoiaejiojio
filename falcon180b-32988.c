//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: futuristic
#include <stdio.h>
#include <math.h>

// Futuristic Calculator Functions
void power(double base, double exponent) {
    printf("%g^%g = %g\n", base, exponent, pow(base, exponent));
}

void square_root(double num) {
    printf("sqrt(%g) = %g\n", num, sqrt(num));
}

void factorial(int num) {
    if (num == 0) {
        printf("Factorial of 0 is 1\n");
    } else {
        int result = 1;
        for (int i = 1; i <= num; i++) {
            result *= i;
        }
        printf("Factorial of %d is %d\n", num, result);
    }
}

// Futuristic Calculator Main Function
int main() {
    int choice;
    double num1, num2;

    do {
        printf("\n");
        printf("1. Power\n");
        printf("2. Square Root\n");
        printf("3. Factorial\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the base number: ");
                scanf("%lf", &num1);
                printf("Enter the exponent: ");
                scanf("%lf", &num2);
                power(num1, num2);
                break;

            case 2:
                printf("Enter the number: ");
                scanf("%lf", &num1);
                square_root(num1);
                break;

            case 3:
                printf("Enter the number: ");
                scanf("%d", &num1);
                factorial(num1);
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}