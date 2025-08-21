//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_LEN 100
#define PI 3.14159265358979323846

int main() {
    char input[MAX_LEN];
    double num1, num2, result = 0;
    int choice;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter 'q' to quit.\n");

    while (1) {
        printf("Enter your operation: ");
        fgets(input, MAX_LEN, stdin);

        if (tolower(input[0]) == 'q') {
            break;
        }

        if (sscanf(input, "%lf %c %lf", &num1, &choice, &num2)!= 3) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        switch (choice) {
            case '+':
                result = num1 + num2;
                break;
            case '-':
                result = num1 - num2;
                break;
            case '*':
                result = num1 * num2;
                break;
            case '/':
                if (num2 == 0) {
                    printf("Error: Division by zero.\n");
                } else {
                    result = num1 / num2;
                }
                break;
            case '^':
                result = pow(num1, num2);
                break;
            case's':
                result = sin(num1);
                break;
            case 'c':
                result = cos(num1);
                break;
            case 't':
                result = tan(num1);
                break;
            case 'l':
                result = log(num1);
                break;
            case 'n':
                result = num1 * log(num2);
                break;
            default:
                printf("Invalid operation. Please try again.\n");
        }

        printf("Result: %.2lf\n", result);
    }

    return 0;
}