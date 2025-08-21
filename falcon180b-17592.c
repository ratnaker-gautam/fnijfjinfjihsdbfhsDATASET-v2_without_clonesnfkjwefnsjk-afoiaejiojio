//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int n, i, j, k;
    double x, y, z, sum = 0;
    char choice;
    struct tm *t;
    time_t now;
    srand(time(NULL));

    printf("Enter the value of n: ");
    scanf("%d", &n);

    printf("Enter the first number: ");
    scanf("%lf", &x);

    printf("Enter the second number: ");
    scanf("%lf", &y);

    printf("Enter the operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    scanf("%c", &choice);

    switch(choice) {
        case '1':
            for(i = 0; i < n; i++) {
                x += rand() % 10;
                y += rand() % 10;
                sum += x + y;
            }
            printf("The sum of %d random numbers is: %.2lf\n", n, sum);
            break;
        case '2':
            for(i = 0; i < n; i++) {
                x -= rand() % 10;
                y -= rand() % 10;
                sum += x - y;
            }
            printf("The difference of %d random numbers is: %.2lf\n", n, sum);
            break;
        case '3':
            for(i = 0; i < n; i++) {
                x *= rand() % 10;
                y *= rand() % 10;
                sum += x * y;
            }
            printf("The product of %d random numbers is: %.2lf\n", n, sum);
            break;
        case '4':
            for(i = 0; i < n; i++) {
                if(rand() % 2 == 0) {
                    x /= rand() % 10;
                    y /= rand() % 10;
                } else {
                    x /= rand() % 10 + 1;
                    y /= rand() % 10 + 1;
                }
                sum += x / y;
            }
            printf("The quotient of %d random numbers is: %.2lf\n", n, sum);
            break;
        case '5':
            for(i = 0; i < n; i++) {
                x = pow(x, rand() % 10);
                y = pow(y, rand() % 10);
                sum += x * y;
            }
            printf("The power of %d random numbers is: %.2lf\n", n, sum);
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}