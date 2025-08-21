//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Virus signature database
char *virus_signatures[] = {"OMG!", "VIRUS DETECTED!", "RUN FOR YOUR LIFE!", "YOU'RE DOOMED!"};

// Scan file for viruses
int scan_file(char *filename) {
  // Open file
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Read file contents
  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), fp) != NULL) {
    // Check for virus signatures
    for (int i = 0; i < sizeof(virus_signatures) / sizeof(char *); i++) {
      if (strstr(buffer, virus_signatures[i]) != NULL) {
        // Virus detected!
        fclose(fp);
        return 1;
      }
    }
  }

  // No virus detected
  fclose(fp);
  return 0;
}

// Main function
int main(int argc, char **argv) {
  // Check for valid arguments
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  // Scan file
  int result = scan_file(argv[1]);

  // Print results
  if (result == 1) {
    printf("HOLY MOLY! Virus detected in %s!\n", argv[1]);
  } else {
    printf("Whew! No viruses found in %s.\n", argv[1]);
  }

  return 0;
}