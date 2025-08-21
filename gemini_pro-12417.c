//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFERSIZE 1024

int main() {
  // Let's grab the Wi-Fi signal strength, shall we?
  char command[] = "iwconfig wlan0";
  char buffer[BUFFERSIZE];

  // Open the Wi-Fi command pipe
  FILE *fp = popen(command, "r");
  if (fp == NULL) {
    perror("popen");
    return EXIT_FAILURE;
  }

  // Read the output into a buffer
  fread(buffer, BUFFERSIZE, 1, fp);

  // Close the pipe
  pclose(fp);

  // Now, let's parse the output and find that signal strength
  char *signal_level = strstr(buffer, "Signal level=");
  if (signal_level == NULL) {
    perror("strstr");
    return EXIT_FAILURE;
  }

  // Extract the actual signal strength
  signal_level += strlen("Signal level=");
  int strength = atoi(signal_level);

  // Let's get creative and print the signal strength in a fun way!
  printf("Wi-Fi Signal Strength: ");

  if (strength < 25) {
    printf("😭 Oh no, it's a ghost signal!");
  } else if (strength < 50) {
    printf("😐 Weak like a baby chick");
  } else if (strength < 75) {
    printf("🙂 Not too shabby, but it could be better");
  } else if (strength < 90) {
    printf("😁 Strong and steady");
  } else {
    printf("💪 💪 💪 Excellent!");
  }

  printf("\n");

  return EXIT_SUCCESS;
}