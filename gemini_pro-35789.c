//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: retro
// Retro Intrusion Detection System
// Beep Boop! Welcome to the 8-bit Sentinel.
// We shall scour the network for nefarious activities!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void raise_alarm(); // We'll raise the alarm if we spot something fishy

// Our trusty packet inspector
int inspect_packet(char *packet, int size) {
  // Check for suspicious patterns
  if (strstr(packet, "HACK")) return 1;
  if (strstr(packet, "VIRUS")) return 1;
  // Looks clean!
  return 0;
}

// Let's start scanning
int main(int argc, char **argv) {
  // The network is our battlefield
  char network[10240]; // 10 KB of glory

  // Infinite loop - we'll guard the network forever!
  while (1) {
    // Read the network data into our digital fortress
    int n = fread(network, sizeof(char), sizeof(network), stdin);
    if (n <= 0) break; // No more data? End of the line!

    // Loop through each byte, one at a time
    for (int i = 0; i < n; i++) {
      // Examine each byte for signs of trouble
      if (inspect_packet(&network[i], 1)) {
        // We've got a rogue element!
        raise_alarm();
        break;
      }
    }
  }

  // Farewell message - may our scanners rest in peace
  printf("8-bit Sentinel: Signing off, Commander.\n");
  return 0;
}

// The alarm bell - let the world know something's amiss!
void raise_alarm() {
  printf("**BEEP BOOP** INTRUSION DETECTED! **BEEP BOOP**\n");
}