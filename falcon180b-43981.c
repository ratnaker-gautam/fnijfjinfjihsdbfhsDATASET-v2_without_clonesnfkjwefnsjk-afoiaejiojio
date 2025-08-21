//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: satisfied
#include <stdio.h>
#include <math.h>

int main() {
    int num;
    double base, exponent, result;
    char choice;

    printf("Welcome to the Math Calculator!\n");

    while(1) {
        printf("\n");
        printf("1. Square\n");
        printf("2. Cube\n");
        printf("3. Square root\n");
        printf("4. Cube root\n");
        printf("5. Power\n");
        printf("6. Logarithm\n");
        printf("7. Exit\n");
        printf("\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                printf("Enter the number to be squared: ");
                scanf("%d", &num);
                result = pow(num, 2);
                printf("%.0f squared is %.0f\n", num, result);
                break;

            case '2':
                printf("Enter the number to be cubed: ");
                scanf("%d", &num);
                result = pow(num, 3);
                printf("%.0f cubed is %.0f\n", num, result);
                break;

            case '3':
                printf("Enter the number to find the square root: ");
                scanf("%d", &num);
                result = sqrt(num);
                printf("Square root of %.0f is %.2f\n", num, result);
                break;

            case '4':
                printf("Enter the number to find the cube root: ");
                scanf("%d", &num);
                result = cbrt(num);
                printf("Cube root of %.0f is %.2f\n", num, result);
                break;

            case '5':
                printf("Enter the base number: ");
                scanf("%d", &base);
                printf("Enter the exponent: ");
                scanf("%d", &exponent);
                result = pow(base, exponent);
                printf("%.0f raised to the power of %.0f is %.0f\n", base, exponent, result);
                break;

            case '6':
                printf("Enter the number to find the logarithm: ");
                scanf("%d", &num);
                result = log(num);
                printf("Logarithm of %.0f is %.2f\n", num, result);
                break;

            case '7':
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}