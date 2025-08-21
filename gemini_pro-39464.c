//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    uint64_t value;
    int length;
    bool negative;
} BinaryNumber;

BinaryNumber createBinaryNumber(uint64_t value) {
    BinaryNumber bn;
    bn.value = value;
    bn.length = 64;
    bn.negative = false;
    return bn;
}

BinaryNumber createNegativeBinaryNumber(uint64_t value) {
    BinaryNumber bn;
    bn.value = value;
    bn.length = 64;
    bn.negative = true;
    return bn;
}

BinaryNumber addBinaryNumbers(BinaryNumber a, BinaryNumber b) {
    BinaryNumber result;
    result.length = a.length + b.length;
    result.value = a.value + b.value;
    result.negative = false;
    return result;
}

BinaryNumber subtractBinaryNumbers(BinaryNumber a, BinaryNumber b) {
    BinaryNumber result;
    result.length = a.length + b.length;
    result.value = a.value - b.value;
    result.negative = false;
    return result;
}

BinaryNumber multiplyBinaryNumbers(BinaryNumber a, BinaryNumber b) {
    BinaryNumber result;
    result.length = a.length + b.length;
    result.value = a.value * b.value;
    result.negative = false;
    return result;
}

BinaryNumber divideBinaryNumbers(BinaryNumber a, BinaryNumber b) {
    BinaryNumber result;
    result.length = a.length + b.length;
    result.value = a.value / b.value;
    result.negative = false;
    return result;
}

BinaryNumber moduloBinaryNumbers(BinaryNumber a, BinaryNumber b) {
    BinaryNumber result;
    result.length = a.length + b.length;
    result.value = a.value % b.value;
    result.negative = false;
    return result;
}

BinaryNumber shiftLeftBinaryNumber(BinaryNumber a, int n) {
    BinaryNumber result;
    result.length = a.length + n;
    result.value = a.value << n;
    result.negative = false;
    return result;
}

BinaryNumber shiftRightBinaryNumber(BinaryNumber a, int n) {
    BinaryNumber result;
    result.length = a.length - n;
    result.value = a.value >> n;
    result.negative = false;
    return result;
}

BinaryNumber rotateLeftBinaryNumber(BinaryNumber a, int n) {
    BinaryNumber result;
    result.length = a.length;
    result.value = (a.value << n) | (a.value >> (a.length - n));
    result.negative = false;
    return result;
}

BinaryNumber rotateRightBinaryNumber(BinaryNumber a, int n) {
    BinaryNumber result;
    result.length = a.length;
    result.value = (a.value >> n) | (a.value << (a.length - n));
    result.negative = false;
    return result;
}

int compareBinaryNumbers(BinaryNumber a, BinaryNumber b) {
    if (a.length != b.length) {
        return a.length - b.length;
    }
    if (a.value != b.value) {
        return a.value - b.value;
    }
    return 0;
}

void printBinaryNumber(BinaryNumber bn) {
    if (bn.negative) {
        printf("-");
    }
    for (int i = bn.length - 1; i >= 0; i--) {
        printf("%d", (bn.value >> i) & 1);
    }
    printf("\n");
}

int main() {
    BinaryNumber a = createBinaryNumber(0x123456789ABCDEF);
    BinaryNumber b = createNegativeBinaryNumber(0x9876543210FEDCBA);
    BinaryNumber c = addBinaryNumbers(a, b);
    BinaryNumber d = subtractBinaryNumbers(a, b);
    BinaryNumber e = multiplyBinaryNumbers(a, b);
    BinaryNumber f = divideBinaryNumbers(a, b);
    BinaryNumber g = moduloBinaryNumbers(a, b);
    BinaryNumber h = shiftLeftBinaryNumber(a, 4);
    BinaryNumber i = shiftRightBinaryNumber(a, 4);
    BinaryNumber j = rotateLeftBinaryNumber(a, 4);
    BinaryNumber k = rotateRightBinaryNumber(a, 4);
    printf("a = ");
    printBinaryNumber(a);
    printf("b = ");
    printBinaryNumber(b);
    printf("c = ");
    printBinaryNumber(c);
    printf("d = ");
    printBinaryNumber(d);
    printf("e = ");
    printBinaryNumber(e);
    printf("f = ");
    printBinaryNumber(f);
    printf("g = ");
    printBinaryNumber(g);
    printf("h = ");
    printBinaryNumber(h);
    printf("i = ");
    printBinaryNumber(i);
    printf("j = ");
    printBinaryNumber(j);
    printf("k = ");
    printBinaryNumber(k);
    return 0;
}