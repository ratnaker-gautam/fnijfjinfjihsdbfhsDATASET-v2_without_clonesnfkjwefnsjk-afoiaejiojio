//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    int num1, num2, operator, result;
    char choice;

    // Seed for random number generator
    srand(time(NULL));

    do {
        printf("Enter 'a' for addition,'s' for subtraction,'m' for multiplication, 'd' for division, 'p' for power, or 'q' to quit:\n");
        scanf("%c", &choice);

        // Generate random numbers
        num1 = rand_num(1, 100);
        num2 = rand_num(1, 100);

        switch(choice) {
            case 'a':
                result = num1 + num2;
                printf("Result: %d + %d = %d\n", num1, num2, result);
                break;
            case's':
                result = num1 - num2;
                printf("Result: %d - %d = %d\n", num1, num2, result);
                break;
            case'm':
                result = num1 * num2;
                printf("Result: %d * %d = %d\n", num1, num2, result);
                break;
            case 'd':
                if(num2 == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                }
                else {
                    result = num1 / num2;
                    printf("Result: %d / %d = %.2f\n", num1, num2, (float)result);
                }
                break;
            case 'p':
                result = pow(num1, num2);
                printf("Result: %d^%d = %d\n", num1, num2, result);
                break;
            case 'q':
                printf("Exiting program...\n");
                break;
            default:
                printf("Error: Invalid choice.\n");
        }

    } while(choice!= 'q');

    return 0;
}