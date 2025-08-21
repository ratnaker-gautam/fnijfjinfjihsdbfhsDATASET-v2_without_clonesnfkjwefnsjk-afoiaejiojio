//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Retro-style ASCII art of a microphone
const char *mic_art =
"  ______            \n"
" /      \\           \n"
"|.------.|           \n"
"| |    | |           \n"
"| |____| |           \n"
"|        |   _____   \n"
"|        |  |     |  \n"
"|        |  |     |  \n"
"|________|  |_____|  \n"
"        .-'  _____  '-.\n"
"       /   .-'_____'-.   \\\n"
"      /   /.'       '.\\   \\\n"
"     /   / /         \\ \\   \\\n"
"    /   / /           \\ \\   \\\n"
"   /   / '             ' \\   \\\n"
"  /   /                  \\   \\\n"
" /   /                    \\   \\\n"
"/.__/                      \\..\\\n"
"        .-'_____.---.   \n"
"       /   .-'   |   \\  \n"
"      /   /     |    \\ \n"
"     /   /      |     \\ \n"
"    /   /       |      \\ \n"
"   /   /        |       \\ \n"
"  /   /         |        \\ \n"
" /   /          |         \\ \n"
"/___/___________|__________\\";

// Function to generate a random sample
float rand_sample() {
  return (float)rand() / RAND_MAX;
}

// Function to apply a simple filter to a sample
float filter(float sample) {
  return sample * 0.5;
}

// Function to print a sample in retro-style ASCII
void print_sample(float sample) {
  int level = (int)(sample * 100);
  for (int i = 0; i < level; i++) {
    printf("|");
  }
  for (int i = 0; i < 100 - level; i++) {
    printf(" ");
  }
  printf("|\n");
}

int main() {
  // Print the microphone ASCII art
  printf("%s", mic_art);

  // Generate and filter 100 samples
  for (int i = 0; i < 100; i++) {
    float sample = rand_sample();
    sample = filter(sample);
    print_sample(sample);
  }

  return 0;
}