//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char operator;
    float value;
} Calculator;

Calculator operators[] = {
    {'+', 1.0},
    {'-', -1.0},
    {'*', 1.0},
    {'/', -1.0},
    {'^', 1.0}
};

int main() {
    int choice, num1, num2;
    char input[MAX_LENGTH];
    float result;

    printf("Welcome to the Retro Scientific Calculator!\n");
    printf("Enter a number (or 'q' to quit): ");
    scanf("%f", &num1);

    while (1) {
        printf("Enter a number (or 'q' to quit): ");
        scanf("%f", &num2);
        fgets(input, MAX_LENGTH, stdin);

        if (input[0] == 'q') {
            break;
        }

        switch (input[0]) {
            case '+':
                result = num1 + num2;
                printf("%.1f + %.1f = %.1f\n", num1, num2, result);
                break;
            case '-':
                result = num1 - num2;
                printf("%.1f - %.1f = %.1f\n", num1, num2, result);
                break;
            case '*':
                result = num1 * num2;
                printf("%.1f * %.1f = %.1f\n", num1, num2, result);
                break;
            case '/':
                result = num1 / num2;
                printf("%.1f / %.1f = %.1f\n", num1, num2, result);
                break;
            case '^':
                result = pow(num1, num2);
                printf("%.1f ^ %.1f = %.1f\n", num1, num2, result);
                break;
            default:
                printf("Unknown operator: %c\n", input[0]);
                break;
        }
    }

    printf("Thank you for using the Retro Scientific Calculator!\n");
    return 0;
}