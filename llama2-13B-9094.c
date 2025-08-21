//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Happy math time! 😄

int main() {
  int happy_numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  int happy_sum = 0;

  // Let's play a game of happy math! 🎉
  for (int i = 0; i < 9; i++) {
    happy_sum += happy_numbers[i];
    if (happy_sum == 10) {
      printf("Yay! We found a happy number! 😄\n");
      happy_sum = 0;
    }
  }

  // Let's get silly! 😜
  for (int i = 0; i < 9; i++) {
    happy_numbers[i] *= 2;
  }
  happy_sum = 0;

  // Now let's play again! 🎮
  for (int i = 0; i < 9; i++) {
    happy_sum += happy_numbers[i];
    if (happy_sum == 20) {
      printf("Woohoo! We found TWO happy numbers! 😍\n");
      happy_sum = 0;
    }
  }

  // Time to get creative! 🎨
  for (int i = 0; i < 9; i++) {
    happy_numbers[i] = i * 3 + 5;
  }
  happy_sum = 0;

  // Last but not least, let's play one more time! 🎉
  for (int i = 0; i < 9; i++) {
    happy_sum += happy_numbers[i];
    if (happy_sum == 30) {
      printf("Holy cow! We found THREE happy numbers! 😲\n");
      happy_sum = 0;
    }
  }

  return 0;
}