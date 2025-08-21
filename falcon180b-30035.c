//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("Enter 1 for addition, 2 for subtraction, 3 for multiplication, 4 for division, 5 for square root, 6 for power, 7 for factorial\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers to add:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;
        case 2:
            printf("Enter two numbers to subtract:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;
        case 3:
            printf("Enter two numbers to multiply:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;
        case 4:
            printf("Enter two numbers to divide:\n");
            scanf("%lf %lf", &num1, &num2);
            if(num2!= 0) {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            } else {
                printf("Error: Division by zero\n");
            }
            break;
        case 5:
            printf("Enter a number to find the square root:\n");
            scanf("%lf", &num1);
            if(num1 >= 0) {
                result = sqrt(num1);
                printf("Result: %lf\n", result);
            } else {
                printf("Error: Negative number\n");
            }
            break;
        case 6:
            printf("Enter a number and its power:\n");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 7:
            printf("Enter a number to find its factorial:\n");
            scanf("%d", &num1);
            result = 1;
            for(int i = 1; i <= num1; i++) {
                result *= i;
            }
            printf("Result: %lf\n", result);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}