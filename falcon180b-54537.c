//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Bitwise operations example program */

int main()
{
    unsigned char byte1 = 0xAA;
    unsigned char byte2 = 0x55;

    printf("Byte 1: %02X\n", byte1);
    printf("Byte 2: %02X\n", byte2);

    /* Bitwise AND operation */
    unsigned char result1 = byte1 & byte2;
    printf("Bitwise AND result: %02X\n", result1);

    /* Bitwise OR operation */
    unsigned char result2 = byte1 | byte2;
    printf("Bitwise OR result: %02X\n", result2);

    /* Bitwise XOR operation */
    unsigned char result3 = byte1 ^ byte2;
    printf("Bitwise XOR result: %02X\n", result3);

    /* Bitwise NOT operation */
    unsigned char result4 = ~byte1;
    printf("Bitwise NOT result: %02X\n", result4);

    /* Bitwise left shift operation */
    unsigned char result5 = byte1 << 2;
    printf("Bitwise left shift result: %02X\n", result5);

    /* Bitwise right shift operation */
    unsigned char result6 = byte1 >> 2;
    printf("Bitwise right shift result: %02X\n", result6);

    /* Bitwise complement operation */
    unsigned char result7 = ~byte1 & byte2;
    printf("Bitwise complement result: %02X\n", result7);

    /* Bitwise set operation */
    unsigned char result8 = byte1 | (0x01 << 3);
    printf("Bitwise set result: %02X\n", result8);

    /* Bitwise clear operation */
    unsigned char result9 = byte1 & ~(0x01 << 3);
    printf("Bitwise clear result: %02X\n", result9);

    return 0;
}