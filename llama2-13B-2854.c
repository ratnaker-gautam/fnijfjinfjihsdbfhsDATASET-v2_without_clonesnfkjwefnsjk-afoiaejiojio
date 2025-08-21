//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: medieval
#include <stdio.h>
#include <time.h>

#define BENCHMARK_COUNT 1000
#define BENCHMARK_SIZE 1024

void knight_rider(int num_iterations) {
  int i;
  for (i = 0; i < num_iterations; i++) {
    // Armor up!
    int armor = (rand() % 10) + 1;
    int shield = (rand() % 10) + 1;
    int sword = (rand() % 10) + 1;

    // Charge!
    for (int j = 0; j < BENCHMARK_SIZE; j++) {
      if (armor > 0) {
        // Defend!
        if (shield > 0) {
          armor -= shield;
        } else {
          armor -= sword;
        }
      } else {
        // Attack!
        if (sword > 0) {
          sword -= armor;
        }
      }
    }
  }
}

int main() {
  clock_t start, end;

  // Warm up the armor
  knight_rider(100);

  // Benchmarking!
  start = clock();
  for (int i = 0; i < BENCHMARK_COUNT; i++) {
    knight_rider(BENCHMARK_COUNT);
  }
  end = clock();

  // Print the results
  printf("Benchmarking complete! Elapsed time: %f seconds\n",
         (double)(end - start) / CLOCKS_PER_SEC);

  return 0;
}