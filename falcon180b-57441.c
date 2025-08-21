//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

int main() {

    // Bitwise AND
    int num1 = 10;
    int num2 = 5;
    int result = num1 & num2;
    printf("Bitwise AND of %d and %d is %d\n", num1, num2, result);

    // Bitwise OR
    num1 = 10;
    num2 = 5;
    result = num1 | num2;
    printf("Bitwise OR of %d and %d is %d\n", num1, num2, result);

    // Bitwise XOR
    num1 = 10;
    num2 = 5;
    result = num1 ^ num2;
    printf("Bitwise XOR of %d and %d is %d\n", num1, num2, result);

    // Bitwise NOT
    num1 = 10;
    result = ~num1;
    printf("Bitwise NOT of %d is %d\n", num1, result);

    // Bitwise left shift
    num1 = 5;
    result = num1 << 2;
    printf("Bitwise left shift of %d by 2 is %d\n", num1, result);

    // Bitwise right shift
    num1 = 10;
    result = num1 >> 2;
    printf("Bitwise right shift of %d by 2 is %d\n", num1, result);

    // Bitwise right shift with sign extension
    num1 = -10;
    result = num1 >> 2;
    printf("Bitwise right shift of %d by 2 with sign extension is %d\n", num1, result);

    // Bitwise AND with a mask
    int mask = 0xFF00;
    num1 = 0x12345678;
    result = num1 & mask;
    printf("Bitwise AND of %d with mask %d is %d\n", num1, mask, result);

    // Bitwise OR with a mask
    mask = 0x00FF;
    num1 = 0x12345678;
    result = num1 | mask;
    printf("Bitwise OR of %d with mask %d is %d\n", num1, mask, result);

    // Bitwise XOR with a mask
    mask = 0xFF00;
    num1 = 0x12345678;
    result = num1 ^ mask;
    printf("Bitwise XOR of %d with mask %d is %d\n", num1, mask, result);

    return 0;
}