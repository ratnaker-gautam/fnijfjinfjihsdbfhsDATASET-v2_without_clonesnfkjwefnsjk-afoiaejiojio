//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_PRIME_NUMBER_TO_GENERATE 1000000

int main(int argc, char* argv[]) {
  // Turing machine initialization
  int tape[MAX_PRIME_NUMBER_TO_GENERATE];
  memset(tape, 0, sizeof(tape));
  int head = 0;

  // Turing machine rules
  int rules[10][3] = {
    {0, 1, 1}, // If the current cell is 0, write 1 and move right
    {1, 0, -1}, // If the current cell is 1, write 0 and move left
    {2, 1, 1}, // If the current cell is 2, write 1 and move right
    {3, 2, -1}, // If the current cell is 3, write 2 and move left
    {4, 1, 1}, // If the current cell is 4, write 1 and move right
    {5, 2, -1}, // If the current cell is 5, write 2 and move left
    {6, 1, 1}, // If the current cell is 6, write 1 and move right
    {7, 2, -1}, // If the current cell is 7, write 2 and move left
    {8, 1, 1}, // If the current cell is 8, write 1 and move right
    {9, 2, -1}, // If the current cell is 9, write 2 and move left
  };

  // Generate prime numbers
  int prime_number_count = 0;
  while (prime_number_count < MAX_PRIME_NUMBER_TO_GENERATE) {
    // Execute Turing machine rule
    int current_cell = tape[head];
    int next_cell = rules[current_cell][1];
    int next_head = head + rules[current_cell][2];

    // Check if the next cell is out of bounds
    if (next_head < 0 || next_head >= MAX_PRIME_NUMBER_TO_GENERATE) {
      printf("Error: Turing machine head out of bounds\n");
      return 1;
    }

    // Update Turing machine tape and head
    tape[head] = next_cell;
    head = next_head;

    // Check if the current cell is a prime number
    if (current_cell == 1) {
      prime_number_count++;
    }
  }

  // Print the prime numbers
  for (int i = 0; i < MAX_PRIME_NUMBER_TO_GENERATE; i++) {
    if (tape[i] == 1) {
      printf("%d ", i);
    }
  }

  printf("\n");
  return 0;
}