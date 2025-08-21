//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char byte;

void DisplayBin(byte x, int n, const char *caption) {
  printf("%s: ", caption);
  for (int i = n - 1; i >= 0; i--) {
    putchar(x & (1 << i) ? '1' : '0');
  }
  printf("\n");
}

int main(void) {
  // Create a hypothetical post-apocalyptic environment
  int population = 50000;
  int resources = 10000;
  int threats = 1000;

  // Use bitwise operations to represent each factor
  byte flags = (threats << 6) | (resources << 2) | population;

  // Analyze the current state
  DisplayBin(flags, 8, "Flags");
  DisplayBin(population, 16, "Population");
  DisplayBin(resources, 16, "Resources");
  DisplayBin(threats, 16, "Threats");

  // Apply radiation treatment (reduces population but also resources)
  flags = flags & ~(1 << 0);  // Clear the least significant bit (population)
  flags = flags & ~(1 << 1);  // Clear the second least significant bit (resources)
  DisplayBin(flags, 8, "Flags (after radiation)");

  // Scavenge for more resources
  flags = flags | (1 << 3);   // Set the fourth bit (resources)
  DisplayBin(flags, 8, "Flags (after scavenging)");

  // Gather population from other settlements
  flags = flags | (1 << 0);   // Set the first bit (population)
  DisplayBin(flags, 8, "Flags (after gathering)");

  // Prepare for imminent threat
  flags = flags | (1 << 6);   // Set the seventh bit (threats)
  DisplayBin(flags, 8, "Flags (prepares for threat)");

  // Unveil the doomsday device
  flags = flags | (1 << 7);   // Set the most significant bit (doomsday)
  DisplayBin(flags, 8, "Flags (activates doomsday device)");

  printf("\nGame Over.\n");
  return 0;
}