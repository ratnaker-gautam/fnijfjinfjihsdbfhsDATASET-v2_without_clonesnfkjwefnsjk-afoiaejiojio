//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[100];
    double num1, num2, result;
    int choice;

    while(1) {
        printf("Enter an expression: ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if(strcmp(input, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        }

        if(sscanf(input, "%lf %c %lf", &num1, &choice, &num2)!= 3) {
            printf("Invalid expression!\n");
            continue;
        }

        switch(choice) {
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
                if(num2 == 0) {
                    printf("Division by zero!\n");
                    continue;
                }
                result = num1 / num2;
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
                result = sqrt(num1);
                break;
            default:
                printf("Invalid operation!\n");
                continue;
        }

        printf("Result: %lf\n", result);
    }

    return 0;
}