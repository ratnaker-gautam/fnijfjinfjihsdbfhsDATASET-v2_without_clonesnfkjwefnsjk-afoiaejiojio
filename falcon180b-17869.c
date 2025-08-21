//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double x, y, z, result;
    int choice;

    // Input validation loop
    while (1) {
        printf("Enter x: ");
        if (scanf("%lf", &x)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            fflush(stdin);
            continue;
        }
        printf("Enter y: ");
        if (scanf("%lf", &y)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            fflush(stdin);
            continue;
        }
        printf("Enter z: ");
        if (scanf("%lf", &z)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            fflush(stdin);
            continue;
        }
        break;
    }

    // Calculate result based on user choice
    printf("Choose an operation:\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Power\n6. Square root\n7. Natural logarithm\n8. Logarithm with base 10\n9. Exponential\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            result = x + y + z;
            break;
        case 2:
            result = x - y - z;
            break;
        case 3:
            result = x * y * z;
            break;
        case 4:
            result = x / (y * z);
            break;
        case 5:
            result = pow(x, y + z);
            break;
        case 6:
            result = sqrt(x + y + z);
            break;
        case 7:
            result = log(x + y + z);
            break;
        case 8:
            result = log10(x + y + z);
            break;
        case 9:
            result = exp(x + y + z);
            break;
        default:
            printf("Invalid choice. Please choose a valid operation.\n");
            return 1;
    }

    // Output result
    printf("Result: %.2lf\n", result);

    return 0;
}