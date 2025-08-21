//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: interoperable
#include <stdio.h>

/* Bitwise OR */
int bitwise_or(int x, int y) {
    return x | y;
}

/* Bitwise AND */
int bitwise_and(int x, int y) {
    return x & y;
}

/* Bitwise XOR */
int bitwise_xor(int x, int y) {
    return x ^ y;
}

/* Bitwise NOT */
int bitwise_not(int x) {
    return ~x;
}

/* Bitwise Left Shift */
int bitwise_left_shift(int x, int y) {
    return x << y;
}

/* Bitwise Right Shift */
int bitwise_right_shift(int x, int y) {
    return x >> y;
}

int main() {
    int x = 10;
    int y = 5;

    /* Bitwise OR */
    printf("Bitwise OR: %d\n", bitwise_or(x, y));

    /* Bitwise AND */
    printf("Bitwise AND: %d\n", bitwise_and(x, y));

    /* Bitwise XOR */
    printf("Bitwise XOR: %d\n", bitwise_xor(x, y));

    /* Bitwise NOT */
    printf("Bitwise NOT: %d\n", bitwise_not(x));

    /* Bitwise Left Shift */
    printf("Bitwise Left Shift: %d\n", bitwise_left_shift(x, 2));

    /* Bitwise Right Shift */
    printf("Bitwise Right Shift: %d\n", bitwise_right_shift(x, 2));

    return 0;
}