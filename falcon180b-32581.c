//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the maximum number of operands
#define MAX_OPERANDS 1000

int main() {
    srand(time(0));
    
    // initialize the operands array
    int operands[MAX_OPERANDS];
    int num_operands = 0;
    
    // generate random operands
    for (int i = 0; i < MAX_OPERANDS && num_operands < 10; i++) {
        operands[num_operands] = rand() % 1000;
        num_operands++;
    }
    
    // print the operands
    printf("The operands are:\n");
    for (int i = 0; i < num_operands; i++) {
        printf("%d ", operands[i]);
    }
    printf("\n");
    
    // perform arithmetic operations
    int result = 0;
    char operation = '+';
    int num1 = operands[rand() % num_operands];
    int num2 = operands[rand() % num_operands];
    
    switch (operation) {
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
                printf("Error: Division by zero is not allowed.\n");
                return 1;
            }
            result = num1 / num2;
            break;
        default:
            printf("Error: Invalid operation.\n");
            return 1;
    }
    
    // print the result
    printf("The result is: %d\n", result);
    
    return 0;
}