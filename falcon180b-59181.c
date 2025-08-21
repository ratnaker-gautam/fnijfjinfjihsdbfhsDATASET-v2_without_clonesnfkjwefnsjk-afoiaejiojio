//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: artistic
#include <stdio.h>

int main() {
    int a = 0b10101010;
    int b = 0b01010101;
    int c = 0b11001100;
    int d = 0b00110011;
    int e = 0b11111111;
    int f = 0b00000001;

    // Bitwise AND operation
    int result1 = a & b;
    printf("Bitwise AND operation result: %d\n", result1);

    // Bitwise OR operation
    int result2 = a | b;
    printf("Bitwise OR operation result: %d\n", result2);

    // Bitwise XOR operation
    int result3 = a ^ b;
    printf("Bitwise XOR operation result: %d\n", result3);

    // Bitwise NOT operation
    int result4 = ~a;
    printf("Bitwise NOT operation result: %d\n", result4);

    // Bitwise left shift operation
    int result5 = a << 2;
    printf("Bitwise left shift operation result: %d\n", result5);

    // Bitwise right shift operation
    int result6 = a >> 2;
    printf("Bitwise right shift operation result: %d\n", result6);

    // Bitwise AND operation with all 1s
    int result7 = e & a;
    printf("Bitwise AND operation with all 1s result: %d\n", result7);

    // Bitwise OR operation with all 0s
    int result8 = f | e;
    printf("Bitwise OR operation with all 0s result: %d\n", result8);

    // Bitwise XOR operation with all 0s
    int result9 = f ^ e;
    printf("Bitwise XOR operation with all 0s result: %d\n", result9);

    // Bitwise NOT operation with all 0s
    int result10 = ~f;
    printf("Bitwise NOT operation with all 0s result: %d\n", result10);

    // Bitwise left shift operation with all 0s
    int result11 = f << 4;
    printf("Bitwise left shift operation with all 0s result: %d\n", result11);

    // Bitwise right shift operation with all 0s
    int result12 = f >> 4;
    printf("Bitwise right shift operation with all 0s result: %d\n", result12);

    return 0;
}