//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num1, num2, result;
    
    printf("Welcome to the Arithmetic Puzzle Game!\n");
    printf("I will generate two numbers and an operator.\n");
    printf("Your task is to find the result of the operation.\n");
    printf("Are you ready? (y/n): ");
    char play = getchar();
    
    if (play == 'y' || play == 'Y') {
        num1 = rand() % 100 + 1;
        num2 = rand() % 100 + 1;
        int operator = rand() % 4;
        
        switch (operator) {
            case 0:
                printf("The operation is addition.\n");
                result = num1 + num2;
                break;
            case 1:
                printf("The operation is subtraction.\n");
                result = num1 - num2;
                break;
            case 2:
                printf("The operation is multiplication.\n");
                result = num1 * num2;
                break;
            case 3:
                printf("The operation is division.\n");
                if (num2 == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                    return 0;
                }
                result = num1 / num2;
                break;
        }
        
        printf("The numbers are: %d and %d\n", num1, num2);
        printf("The operator is: %d\n", operator);
        printf("The result is: %d\n", result);
        printf("Did you get it right? (y/n): ");
        char answer = getchar();
        
        if (answer == 'y' || answer == 'Y') {
            printf("Congratulations! You got it right!\n");
        } else {
            printf("Sorry, that's incorrect.\n");
        }
    } else {
        printf("Thank you for playing!\n");
    }
    
    return 0;
}