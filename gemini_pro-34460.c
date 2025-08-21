//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Welcome message
void welcome() {
  printf("\n☢️☢️☢️ RADIANT APOCALYPSE INTRUSION DETECTION SYSTEM ☢️☢️☢️\n");
  printf("Scanning the wasteland for threats...\n");
}

// Intrusion detection
int detect_intrusion(char *data) {
  // Check for known threat patterns
  char *threats[] = {"Ghoul", "Super Mutant", "Radroach", "Deathclaw"};
  for (int i = 0; i < sizeof(threats) / sizeof(char *); i++) {
    if (strstr(data, threats[i])) {
      return 1;
    }
  }

  // Check for excessive radiation levels
  int radiation_level = rand() % 100;
  if (radiation_level > 50) {
    return 1;
  }

  // No intrusion detected
  return 0;
}

// Report intrusion
void report_intrusion(char *data) {
  printf("\nALERT! INTRUSION DETECTED!\n");
  printf("Threat: \"%s\"\n", data);
  printf("Prepare for combat or evacuation!\n");
}

// Main function
int main() {
  welcome();

  // Initialize random number generator
  srand(time(NULL));

  // Simulated data from sensors and surveillance
  char data[] = "Scanning... Power levels fluctuating... Detected a group of Ghouls approaching from the north-east.";

  // Detect intrusion
  int result = detect_intrusion(data);

  if (result) {
    report_intrusion(data);
  } else {
    printf("No threats detected. Continue scavenging.\n");
  }

  return 0;
}