//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Use ASCII art to create a visual representation of CPU usage
#define CPU_BAR_WIDTH 20
#define CPU_BAR_HEIGHT 5

void drawCpuBar(int usage) {
  int i, j;
  printf("\nCPU Usage: ");

  // Calculate the number of filled and empty blocks
  int filledBlocks = (usage * CPU_BAR_WIDTH) / 100;
  int emptyBlocks = CPU_BAR_WIDTH - filledBlocks;

  // Draw the filled blocks
  for (i = 0; i < filledBlocks; i++) {
    printf("■");
  }

  // Draw the empty blocks
  for (j = 0; j < emptyBlocks; j++) {
    printf("□");
  }

  // Print the percentage usage
  printf(" (%d%%)", usage);
}

int main() {
  // Initialize the CPU usage
  int cpuUsage = 0;

  // Continuously monitor and display CPU usage
  while (1) {

    // Simulate CPU usage by generating a random number
    // between 0 and 100
    cpuUsage = rand() % 101;

    // Clear the screen
    system("clear");

    // Draw the CPU bar
    drawCpuBar(cpuUsage);

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}