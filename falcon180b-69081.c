//Falcon-180B DATASET v1.0 Category: Recursive ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Recursive function to calculate factorial
long long factorial(int n) {
    if (n == 0)
        return 1;
    else
        return n * factorial(n - 1);
}

// Recursive function to calculate Fibonacci series
void fibonacci(int n) {
    if (n <= 1) {
        printf("%d", n);
        return;
    }
    fibonacci(n - 1);
    printf(" + ");
    fibonacci(n - 2);
}

int main() {
    int choice;

    printf("Enter 1 to calculate factorial\n");
    printf("Enter 2 to calculate Fibonacci series\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            int num;
            printf("Enter a number: ");
            scanf("%d", &num);
            printf("Factorial of %d is %lld\n", num, factorial(num));
            break;
        case 2:
            int term;
            printf("Enter the number of terms: ");
            scanf("%d", &term);
            printf("Fibonacci series up to %d terms:\n", term);
            for (int i = 0; i < term; i++) {
                fibonacci(i);
                printf("\n");
            }
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}