//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 1024
#define POWER_OF_2 1024

typedef struct {
    int base, num;
} binary_t;

binary_t convert(int number, int from_base, int to_base) {
    binary_t result;

    if (from_base == 10 && to_base == 2) {
        result.base = 2;
        result.num = number;
        return result;
    }

    if (from_base == 2 && to_base == 10) {
        result.base = 10;
        result.num = number;
        return result;
    }

    int temp = number;
    int power = 0;

    while (temp > 0) {
        power++;
        temp /= POWER_OF_2;
    }

    result.base = to_base;
    result.num = power;

    if (from_base == 10) {
        int rem = number % POWER_OF_2;
        result.num += rem;
    }

    return result;
}

int main() {
    int num = 42;
    int from_base = 10;
    int to_base = 2;

    binary_t binary = convert(num, from_base, to_base);

    printf("The binary representation of %d in base %d is: %s\n", num, from_base, binary.num > 0 ? "1" : "0");

    return 0;
}