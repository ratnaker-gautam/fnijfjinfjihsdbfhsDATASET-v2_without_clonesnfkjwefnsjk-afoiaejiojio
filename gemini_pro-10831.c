//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: imaginative
// Welcome to the enigmatic realm of Bitwise Operations, where the dance of binary digits weaves a tapestry of possibilities!

// The Sorcerer's Apprentice
// Behold, the Sorcerer's Apprentice, a conjurer with the power to manipulate bits at his command!

#include <stdio.h>
#include <stdlib.h>

// The Sorcerer's Manuscript: A Grimoire of Bitwise Spells
int main() {
  // Chapter 1: The Bitwise Bestiary

  // Introducing the Binary Behemoth:
  unsigned long long behemoth = 0xFFFFFFFFFFFFFFFF;

  // The Sly Shapeshifter:
  unsigned char shapeshifter = 0x5A;

  // The Spectral Shadow:
  int shadow = -1;

  // Chapter 2: The Sorcerer's Rites

  // Rite of Bitwise Conjunction:
  printf("\nBitwise Conjunction (AND: &):\n");
  printf("Behemoth & Shapeshifter = %llx\n", behemoth & shapeshifter);

  // Rite of Bitwise Disjunction:
  printf("\nBitwise Disjunction (OR: |):\n");
  printf("Behemoth | Shapeshifter = %llx\n", behemoth | shapeshifter);

  // Rite of Bitwise Exclusive Disjunction:
  printf("\nBitwise Exclusive Disjunction (XOR: ^):\n");
  printf("Behemoth ^ Shapeshifter = %llx\n", behemoth ^ shapeshifter);

  // Rite of Bitwise Negation:
  printf("\nBitwise Negation (NOT: ~):\n");
  printf("~Shapeshifter = %x\n", ~shapeshifter);

  // Rite of Bitwise Shift:
  printf("\nBitwise Shift (<<, >>):\n");
  printf("Shapeshifter << 2 = %x\n", shapeshifter << 2);
  printf("Shadow >> 1 = %x\n", shadow >> 1);

  // Chapter 3: The Sorcerer's Experiments

  // Experiment with Bitwise Operators:
  unsigned int experiment1 = 0xABCDEF;
  unsigned int experiment2 = 0x56789A;

  printf("\nExperiment 1:\n");
  printf("Experiment1 & Experiment2 = %x\n", experiment1 & experiment2);
  printf("Experiment1 | Experiment2 = %x\n", experiment1 | experiment2);

  // Experiment with Bitwise Flags:
  int flag1 = 0x01;
  int flag2 = 0x02;

  printf("\nExperiment 2:\n");
  printf("Flag1 & flag2 = %x\n", flag1 & flag2);
  printf("Flag1 | flag2 = %x\n", flag1 | flag2);

  // The Sorcerer's Verdict:
  printf("\nBitwise operations are the sorcerer's tools, granting control over the ethereal tapestry of ones and zeros.\n");

  return 0;
}