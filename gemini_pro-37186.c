//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: happy
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Let's have a jolly good time with bitwise operations!

  // First, let's define some happy variables:
  unsigned int sunshine = 0xCAFE;
  unsigned int rainbows = 0xFACE;
  unsigned int unicorns = 0xDEAD;
  unsigned int happiness = 0xBEEF;

  // Now let's play around with them:

  // Bitwise AND - the perfect blend of happiness:
  printf("Sunshine and rainbows: %X\n", sunshine & rainbows);  // 0xFACE

  // Bitwise OR - let's bring in the unicorns!:
  printf("Rainbows or unicorns: %X\n", rainbows | unicorns);  // 0xFACE

  // Bitwise XOR - only the unique bits shine through:
  printf("Unicorns, but not rainbows: %X\n", unicorns ^ rainbows);  // 0xDEAD

  // Bitwise LEFT SHIFT - let's move the sunshine to the left:
  printf("Sunshine shifted left: %X\n", sunshine << 2);  // 0x15FE

  // Bitwise RIGHT SHIFT - now let's shift the happiness to the right:
  printf("Happiness shifted right: %X\n", happiness >> 3);  // 0x7

  // Bitwise NOT - let's turn the rainbows upside down:
  printf("Rainbows inverted: %X\n", ~rainbows);  // 0x0101

  // Let's have a bitwise dance party!

  // Combine sunshine, rainbows, and unicorns with OR:
  unsigned int partyTime = sunshine | rainbows | unicorns;
  printf("Party time: %X\n", partyTime);  // 0xFACE

  // Remove the rainbows with AND NOT:
  partyTime &= ~rainbows;
  printf("Party without rainbows: %X\n", partyTime);  // 0xDEAD

  // Add a touch of happiness with XOR:
  partyTime ^= happiness;
  printf("Party with a dash of happiness: %X\n", partyTime);  // 0xBEEF

  // Shift the party to the left with LEFT SHIFT:
  partyTime <<= 4;
  printf("Party shifted left: %X\n", partyTime);  // 0xFBEE

  // And finally, let's wrap it up with RIGHT SHIFT:
  partyTime >>= 2;
  printf("Party wrapped up: %X\n", partyTime);  // 0x17EE

  // Hooray! We've had a wonderful time playing with bitwise operations. May our code always be filled with joy and happiness!
  return 0;
}