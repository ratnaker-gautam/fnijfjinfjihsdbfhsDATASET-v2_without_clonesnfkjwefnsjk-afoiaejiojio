//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: shape shifting
#include <stdio.h>
#include <stdbool.h>

#define MAX 100

void print_shape(int n) {
    switch (n % 3) {
        case 0:
            printf("  %s  \n", (n % 5) ? "Triangle" : "Square");
            break;
        case 1:
            printf("%%%s%%% \n", (n % 5) ? "  |   " : "Rectangle");
            break;
        case 2:
            printf("%%%s%%% \n", (n % 5) ? "  V   " : "Circle");
            break;
        default:
            printf("  %s  \n", (n % 5) ? "Circle" : "Square");
            break;
    }
}

bool is_prime(int num) {
    if (num <= 1) {
        return false;
    }

    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return false;
        }
    }

    return true;
}

int main() {
    int count = 0, num = 2;

    printf("Generating prime numbers using a shape-shifting style:\n");

    while (count < MAX) {
        if (is_prime(num)) {
            printf("%d is prime\n", num);
            print_shape(num);
            count++;
        }

        num++;
    }

    return 0;
}