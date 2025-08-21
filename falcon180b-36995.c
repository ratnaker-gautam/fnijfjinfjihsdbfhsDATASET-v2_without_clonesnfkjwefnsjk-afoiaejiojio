//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int num;
    double x, y, z, sum, product, quotient, difference, power;
    char choice;

    // Prompt user for input and validate
    printf("Enter a number: ");
    scanf("%d", &num);

    // Ask user for operation choice
    printf("Enter operation choice:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square\n");
    printf("6. Cube\n");
    printf("7. Power\n");
    scanf(" %c", &choice);

    // Perform chosen operation
    switch(choice) {
        case '1':
            printf("Enter second number: ");
            scanf("%d", &num);
            sum = num + num;
            printf("The sum is %d.\n", sum);
            break;
        case '2':
            printf("Enter second number: ");
            scanf("%d", &num);
            difference = num - num;
            printf("The difference is %d.\n", difference);
            break;
        case '3':
            printf("Enter second number: ");
            scanf("%d", &num);
            product = num * num;
            printf("The product is %d.\n", product);
            break;
        case '4':
            printf("Enter second number: ");
            scanf("%d", &num);
            quotient = num / num;
            printf("The quotient is %d.\n", quotient);
            break;
        case '5':
            x = num;
            y = num * num;
            z = num * num * num;
            printf("The square is %d.\n", x * x);
            printf("The cube is %d.\n", y);
            printf("The fourth power is %d.\n", z);
            break;
        case '6':
            x = num;
            y = num * num;
            z = num * num * num;
            printf("The square is %d.\n", x * x);
            printf("The cube is %d.\n", y);
            printf("The fourth power is %d.\n", z);
            break;
        case '7':
            printf("Enter second number: ");
            scanf("%d", &num);
            power = pow(num, num);
            printf("The power is %d.\n", power);
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}