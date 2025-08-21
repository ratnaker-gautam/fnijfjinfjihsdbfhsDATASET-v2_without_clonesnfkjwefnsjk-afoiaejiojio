//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

int main() {
    printf("\nGreetings, welcome to my Scientific Calculator, where we'll explore math's allure!\n\n");
    printf("Let's engage in some mathematical adventures,\nFrom basic arithmetic to intricate equations.\n\n");
    bool quit = false;
    while (!quit) {
        printf("What operation would you like to perform?\n");
        printf("Enter 1 for Addition, 2 for Subtraction, 3 for Multiplication, 4 for Division, 5 for Exponents, 6 for Square Root, 7 for Sine, 8 for Cosine, 9 for Tangent, 10 for Quit: ");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1: {
                int num1, num2;
                printf("Enter two numbers: ");
                scanf("%d %d", &num1, &num2);
                printf("%d + %d = %d\n", num1, num2, num1 + num2);
                break;
            }
            case 2: {
                int num1, num2;
                printf("Enter two numbers: ");
                scanf("%d %d", &num1, &num2);
                printf("%d - %d = %d\n", num1, num2, num1 - num2);
                break;
            }
            case 3: {
                int num1, num2;
                printf("Enter two numbers: ");
                scanf("%d %d", &num1, &num2);
                printf("%d * %d = %d\n", num1, num2, num1 * num2);
                break;
            }
            case 4: {
                int num1, num2;
                printf("Enter two numbers: ");
                scanf("%d %d", &num1, &num2);
                if (num2 == 0) {
                    printf("Division by zero is undefined!\n");
                } else {
                    printf("%d / %d = %f\n", num1, num2, (float) num1 / num2);
                }
                break;
            }
            case 5: {
                int num, power;
                printf("Enter a number and its exponent: ");
                scanf("%d %d", &num, &power);
                printf("%d ^ %d = %lf\n", num, power, pow(num, power));
                break;
            }
            case 6: {
                int num;
                printf("Enter a number: ");
                scanf("%d", &num);
                if (num < 0) {
                    printf("Square root of negative numbers is undefined!\n");
                } else {
                    printf("sqrt(%d) = %lf\n", num, sqrt(num));
                }
                break;
            }
            case 7: {
                int angle;
                printf("Enter an angle in degrees: ");
                scanf("%d", &angle);
                printf("sin(%d) = %lf\n", angle, sin((angle * M_PI) / 180));
                break;
            }
            case 8: {
                int angle;
                printf("Enter an angle in degrees: ");
                scanf("%d", &angle);
                printf("cos(%d) = %lf\n", angle, cos((angle * M_PI) / 180));
                break;
            }
            case 9: {
                int angle;
                printf("Enter an angle in degrees: ");
                scanf("%d", &angle);
                printf("tan(%d) = %lf\n", angle, tan((angle * M_PI) / 180));
                break;
            }
            case 10: {
                printf("Thank you for using my Scientific Calculator! Have a wonderful day ahead!\n");
                quit = true;
                break;
            }
            default: {
                printf("Invalid choice! Please enter a number between 1 and 10.\n");
            }
        }
    }
    return 0;
}