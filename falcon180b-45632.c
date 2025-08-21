//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int num1, num2, num3, num4, num5;
    double result1, result2, result3, result4, result5;
    char choice;

    //Initialize variables
    num1 = rand() % 100;
    num2 = rand() % 100;
    num3 = rand() % 100;
    num4 = rand() % 100;
    num5 = rand() % 100;

    //Menu-driven program
    do {
        printf("Enter choice:\n");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                result1 = num1 + num2;
                printf("Result: %d\n", result1);
                break;
            case '2':
                result2 = num1 - num2;
                printf("Result: %d\n", result2);
                break;
            case '3':
                result3 = num1 * num2;
                printf("Result: %d\n", result3);
                break;
            case '4':
                result4 = num1 / num2;
                printf("Result: %.2f\n", result4);
                break;
            case '5':
                result5 = pow(num1, num2);
                printf("Result: %.2f\n", result5);
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while(choice!= 'q');

    return 0;
}

//End of program