//LLAMA2-13B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <math.h>

int main() {
    double e = 2.71828; // Euler's number
    double pi = 3.14159; // pi
    int n = 10; // number of digits to display

    // display mathematical constants
    printf("Euler's number: %.*f\n", n, e);
    printf("pi: %.*f\n", n, pi);

    // display Fibonacci sequence up to n
    int a = 0, b = 1, c = 0;
    for (int i = 0; i < n; i++) {
        c = a + b;
        a = b;
        b = c;
        printf("%d ", c);
    }
    printf("\n");

    // display Catalan's number
    int cat = 0;
    for (int i = 0; i < n; i++) {
        cat += (i * (i + 1)) / 2;
    }
    printf("Catalan's number: %d\n", cat);

    // display Mersenne prime numbers up to n
    int mersenne = 0;
    for (int i = 2; i < n; i++) {
        if (isPrime(i) && isMersenne(i)) {
            mersenne++;
            printf("%d ", i);
        }
    }
    printf("\n");

    return 0;
}

// isPrime function
int isPrime(int n) {
    if (n == 1) return 0;
    for (int i = 2; i < n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// isMersenne function
int isMersenne(int n) {
    return (n == 2) || (n % 2 == 0);
}