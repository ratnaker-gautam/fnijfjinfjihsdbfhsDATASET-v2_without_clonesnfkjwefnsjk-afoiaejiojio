//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    int num1, num2, choice;
    double result;
    char playAgain;

    // Initializing random seed
    srand(time(NULL));

    // Generating random numbers
    num1 = rand() % 100 + 1;
    num2 = rand() % 100 + 1;

    // Displaying the numbers
    printf("In fair Verona, where we lay our scene,\nTwo noble integers, both alike in dignity,\n");
    printf("Num1 with %d parts, and Num2 with %d;\n", num1, num2);

    // Performing arithmetic operations
    do {
        printf("\nWhat arithmetic operation would you like to perform?\n");
        printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square\n6. Square Root\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                result = num1 + num2;
                printf("\nAddition: %d + %d = %lf\n", num1, num2, result);
                break;
            case 2:
                result = num1 - num2;
                printf("\nSubtraction: %d - %d = %lf\n", num1, num2, result);
                break;
            case 3:
                result = num1 * num2;
                printf("\nMultiplication: %d * %d = %lf\n", num1, num2, result);
                break;
            case 4:
                if(num2 == 0) {
                    printf("\nCannot divide by zero.\n");
                }
                else {
                    result = num1 / num2;
                    printf("\nDivision: %d / %d = %lf\n", num1, num2, result);
                }
                break;
            case 5:
                result = pow(num1, 2);
                printf("\nSquare: %d^2 = %lf\n", num1, result);
                break;
            case 6:
                result = sqrt(num1);
                printf("\nSquare Root: sqrt(%d) = %lf\n", num1, result);
                break;
            default:
                printf("\nInvalid choice.\n");
        }

        // Asking if user wants to play again
        printf("\nWould you like to perform another arithmetic operation? (y/n)\n");
        scanf(" %c", &playAgain);
    } while(playAgain == 'y' || playAgain == 'Y');

    return 0;
}