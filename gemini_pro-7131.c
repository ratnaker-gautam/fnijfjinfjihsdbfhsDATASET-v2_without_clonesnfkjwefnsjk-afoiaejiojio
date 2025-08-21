//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // The cosmic ballet of bitwise operators

    // Act I: The Binary Starry Night

    // Stars twinkle in the ethereal void
    int star1 = 0b10101010;
    int star2 = 0b01010101;

    // A nebulous dance of AND
    int nebula = star1 & star2;

    // An ethereal glow of XOR
    int aurora = star1 ^ star2;

    // Act II: The Celestial Tapestry

    // Threads of OR weave the cosmos
    int tapestry = star1 | star2;

    // The enigmatic symphony of NOT
    int twilight = ~star1;

    // Act III: The Galactic Symphony

    // Binary butterflies flutter in the cosmic breeze
    int butterfly = (star1 << 2) | (star2 >> 3);

    // Stars align in a celestial waltz
    int alignment = (star1 << 4) + (star2 >> 2);

    // The cosmic symphony reaches its crescendo
    int harmony = (nebula & tapestry) | (aurora ^ butterfly);

    // Act IV: The Cosmic Convergence

    // The universe converges in a kaleidoscope of colors
    int convergence = (harmony << 8) | alignment;

    // The surreal tapestry of bitwise artistry

    // The curtain falls, leaving an echo of cosmic wonder
    printf("The cosmic ballet of bitwise operators unfolds:\n\n");
    printf("Starry Night: %d\n", star1);
    printf("Starry Night: %d\n", star2);
    printf("Nebula: %d\n", nebula);
    printf("Aurora: %d\n", aurora);
    printf("Tapestry: %d\n", tapestry);
    printf("Twilight: %d\n", twilight);
    printf("Butterfly: %d\n", butterfly);
    printf("Alignment: %d\n", alignment);
    printf("Harmony: %d\n", harmony);
    printf("Convergence: %d\n", convergence);

    return 0;
}