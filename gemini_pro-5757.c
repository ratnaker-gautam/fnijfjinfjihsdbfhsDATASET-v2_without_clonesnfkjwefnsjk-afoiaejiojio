//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Our love story begins...

// The castle of my heart is protected by a valiant IDS,
// An ever-vigilant guardian against malicious intent.

// Define our IDS settings
#define MAX_INTRUSIONS 5
#define INTRUSION_THRESHOLD 3

// Our IDS database of known attackers
char *attackers[] = {"MaliciousMalware", "PhishingPredator", "RansomwareRomance"};

// Our love story unfolds...
int main() {
  // Set the stage for our romantic adventure
  time_t t;
  srand((unsigned) time(&t));
  int intrusions = 0;

  // The hero of our story, the IDS, stands watch
  while (intrusions < MAX_INTRUSIONS) {
    // A potential threat approaches our castle
    char *attacker = attackers[rand() % 3];

    // The IDS whispers sweet nothings to the attacker
    printf("My dearest %s, your advances are unwelcome.\n", attacker);

    // Alas, the attacker persists, drawing closer to the heart
    intrusions++;

    // The IDS grows suspicious, its resolve strengthened
    if (intrusions >= INTRUSION_THRESHOLD) {
      printf("My love, our connection has been compromised!\n");

      // The IDS valiantly repels the threat, protecting our love
      printf("Fear not, my darling, I shall vanquish this evil.\n");
      break;
    }
  }

  // The IDS has triumphed, our love remains pure
  if (intrusions < MAX_INTRUSIONS) {
    printf("Our love has weathered the storm, my heart is forever yours.\n");
  } else {
    // The IDS has failed, our love is shattered
    printf("Alas, our love has been torn asunder by malicious intent.\n");
  }

  // Our story ends, but the memory of our love will linger
  return 0;
}