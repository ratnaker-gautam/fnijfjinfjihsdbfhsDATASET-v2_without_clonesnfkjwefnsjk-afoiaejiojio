//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: excited
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Welcome to the world of Bitwise Operations!
    printf("Are you ready to explore the mind-bending power of bits?\n");
    printf("Let's dive right in...\n");

    // Meet our trusty bitwise operators: &, |, ^, ~, <<, and >>!
    printf("Let's get to know our bitwise buddies:\n");
    printf("- & (AND): It's the glue that sticks bits together, giving us 1 only if both bits are 1.\n");
    printf("- | (OR): It's the party-starter, throwing a 1 if at least one bit is 1.\n");
    printf("- ^ (XOR): It's the sneaky one, flipping bits if they're different, leaving them alone if they're the same.\n");
    printf("- ~ (NOT): It's the rebel, flipping all the bits into their opposites.\n");
    printf("- << (LEFT SHIFT): It's like a rocket booster, pushing bits to the left, filling empty spaces with zeros.\n");
    printf("- >> (RIGHT SHIFT): It's the reverse, sending bits flying to the right, but watch out, it can sometimes bring in pesky ones!\n");

    // Let's put them to the test!
    int a = 13; // A lucky number: 1101 in binary
    int b = 7; // A prime number: 0111 in binary

    // Let's use AND to find their common ground:
    int andResult = a & b;
    printf("a & b = %d (0101 in binary)\n", andResult);

    // Now, let's OR them up to see what they have in common or different:
    int orResult = a | b;
    printf("a | b = %d (1111 in binary)\n", orResult);

    // Time for XOR to show us their exclusive differences:
    int xorResult = a ^ b;
    printf("a ^ b = %d (1010 in binary)\n", xorResult);

    // Let's flip the bits with NOT:
    int notAResult = ~a;
    printf("~a = %d (1010 in binary)\n", notAResult);

    // Ready for a shift? Let's push a left and right:
    int leftShiftResult = a << 2;
    printf("a << 2 = %d (110100 in binary)\n", leftShiftResult);
    int rightShiftResult = a >> 1;
    printf("a >> 1 = %d (0110 in binary)\n", rightShiftResult);

    // Whoa, that was a wild ride!
    printf("And there you have it, the magical world of bitwise operations.\n");
    printf("Use them wisely, young padawan, and conquer the world of bits!\n");

    return 0;
}