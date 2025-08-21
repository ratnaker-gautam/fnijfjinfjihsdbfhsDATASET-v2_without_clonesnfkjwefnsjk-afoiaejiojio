//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: medieval
// In the realm of bits, where shadows dance,
// I, a humble scribe, pen this missive, with a lance.

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Banners of bytes, brave sir, we unfurl,
    // Each a standard of data, steadfast and true as a pearl.

    unsigned char byte1 = 0b10111111;
    unsigned char byte2 = 0b11001100;

    // And now, the bitwise tournament shall commence,
    // Where each bit battles, with logic as its recompense.

    // Bitwise AND, a gentle squire,
    // Uniting the bits of bytes, like knights in a dire.

    unsigned char and = byte1 & byte2;
    printf("AND: %08b\n", and); // 0b10001100

    // Bitwise OR, a valiant knight,
    // Combining the bits of bytes, shining ever bright.

    unsigned char or = byte1 | byte2;
    printf("OR: %08b\n", or); // 0b11111111

    // Bitwise XOR, a cunning rogue,
    // Toggling the bits of bytes, like a masked rogue.

    unsigned char xor = byte1 ^ byte2;
    printf("XOR: %08b\n", xor); // 0b01110011

    // Bitwise NOT, a solitary knight,
    // Inverting the bits of bytes, in the darkest of night.

    unsigned char not = ~byte1;
    printf("NOT: %08b\n", not); // 0b01000000

    // Bitwise shifts, a courtly dance,
    // Shifting the bits of bytes, like grains in a trance.

    unsigned char left = byte1 << 2;
    printf("Left Shift: %08b\n", left); // 0b11111100

    unsigned char right = byte2 >> 3;
    printf("Right Shift: %08b\n", right); // 0b00110011

    // Bitwise rotations, a graceful spin,
    // Rotating the bits of bytes, like a wheel within a kiln.

    unsigned char leftRotate = byte1 << 4 | byte1 >> 4;
    printf("Left Rotate: %08b\n", leftRotate); // 0b11110011

    unsigned char rightRotate = byte2 >> 4 | byte2 << 4;
    printf("Right Rotate: %08b\n", rightRotate); // 0b00111100

    // Thus, the bitwise tournament draws to a close,
    // With knights and squires departing, their honor exposed.
}