//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: energetic
// A boisterous bitwise escapade!

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Declare our bitwise warriors!
    unsigned char warriorA = 0b11110000;
    unsigned char warriorB = 0b00001111;

    // Unleash the power of AND: a mystical shield that blocks all but the common bits!
    printf("AND: ");
    printf("A: 0b%08u\n", warriorA);
    printf("B: 0b%08u\n", warriorB);
    unsigned char warriorAND = warriorA & warriorB;
    printf("A & B: 0b%08u\n\n", warriorAND);

    // Summon the might of OR: a tempestuous union that combines all the bits in a fiery blaze!
    printf("OR: ");
    printf("A: 0b%08u\n", warriorA);
    printf("B: 0b%08u\n", warriorB);
    unsigned char warriorOR = warriorA | warriorB;
    printf("A | B: 0b%08u\n\n", warriorOR);

    // Engage in a XOR duel: a scintillating dance that flips all the differing bits!
    printf("XOR: ");
    printf("A: 0b%08u\n", warriorA);
    printf("B: 0b%08u\n", warriorB);
    unsigned char warriorXOR = warriorA ^ warriorB;
    printf("A ^ B: 0b%08u\n\n", warriorXOR);

    // Introduce the cunning NOT: a solitary inverter that flips every bit in a cosmic switch!
    printf("NOT: \n");
    printf("A: 0b%08u\n", warriorA);
    unsigned char warriorNOT = ~warriorA;
    printf("~A: 0b%08u\n", warriorNOT);

    // Shift to the rhythm! Let's give our warriors a bit of a spin...
    printf("\nShifts: \n");

    // Left shift: a dance to the left, filling vacant bits with zeros!
    printf("A << 3: 0b%08u\n", warriorA << 3);

    // Right shift (logical): a subtle sway to the right, preserving the sign bit!
    printf("A >> 3: 0b%08u\n", warriorA >> 3);

    // Right shift (arithmetic): a vigorous march to the right, maintaining the number's sign!
    printf("A >> 4: 0b%08u\n", warriorA >> 4);

    return 0;
}