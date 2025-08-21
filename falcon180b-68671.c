//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_binary(unsigned int num) {
    int i;
    for (i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    int x = 42, y = 23, result;
    unsigned int mask = 0x01010101;

    printf("Before XOR:\n");
    print_binary(x);
    printf("\n");
    print_binary(y);
    printf("\n");

    result = x ^ y;
    printf("Result of XOR:\n");
    print_binary(result);
    printf("\n");

    printf("Before AND:\n");
    print_binary(x);
    printf("\n");
    print_binary(y);
    printf("\n");

    result = x & y;
    printf("Result of AND:\n");
    print_binary(result);
    printf("\n");

    printf("Before OR:\n");
    print_binary(x);
    printf("\n");
    print_binary(y);
    printf("\n");

    result = x | y;
    printf("Result of OR:\n");
    print_binary(result);
    printf("\n");

    printf("Before left shift:\n");
    print_binary(x);
    printf("\n");
    result = x << 2;
    printf("Result of left shift:\n");
    print_binary(result);
    printf("\n");

    printf("Before right shift:\n");
    print_binary(x);
    printf("\n");
    result = x >> 2;
    printf("Result of right shift:\n");
    print_binary(result);
    printf("\n");

    printf("Before bitwise NOT:\n");
    print_binary(x);
    printf("\n");
    result = ~x;
    printf("Result of bitwise NOT:\n");
    print_binary(result);
    printf("\n");

    srand(time(NULL));
    int rand_num = rand() % 100;
    printf("Random number between 0 and 99: %d\n", rand_num);

    return 0;
}