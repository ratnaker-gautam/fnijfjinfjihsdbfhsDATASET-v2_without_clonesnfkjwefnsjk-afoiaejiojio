//Falcon-180B DATASET v1.0 Category: Educational ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num1, num2, result;
    char operator;
    
    srand(time(0));
    num1 = rand() % 10 + 1;
    num2 = rand() % 10 + 1;
    operator = rand() % 4;
    
    // Display the two numbers and operator
    printf("The first number is %d\n", num1);
    printf("The second number is %d\n", num2);
    switch(operator) {
        case 0:
            printf("The operator is addition (+)\n");
            break;
        case 1:
            printf("The operator is subtraction (-)\n");
            break;
        case 2:
            printf("The operator is multiplication (*)\n");
            break;
        case 3:
            printf("The operator is division (/)\n");
            break;
    }
    
    // Perform the operation and display the result
    switch(operator) {
        case 0:
            result = num1 + num2;
            printf("The result is %d\n", result);
            break;
        case 1:
            result = num1 - num2;
            printf("The result is %d\n", result);
            break;
        case 2:
            result = num1 * num2;
            printf("The result is %d\n", result);
            break;
        case 3:
            if (num2 == 0) {
                printf("Division by zero is not allowed.\n");
            } else {
                result = num1 / num2;
                printf("The result is %.2f\n", (float)result);
            }
            break;
    }
    
    return 0;
}