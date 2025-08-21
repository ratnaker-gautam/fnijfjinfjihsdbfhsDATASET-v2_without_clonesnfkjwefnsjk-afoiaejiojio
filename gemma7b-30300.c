//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>

void beep(int duration) {
  for (int i = 0; i < duration; i++) {
    printf("\a");
  }
}

int main() {
  int heart_rate = 80;
  int steps_taken = 1000;
  char mood = 'A';

  printf("Welcome to the C Fitness Tracker!\n");

  // Calculate heart rate zone
  int target_heart_rate = heart_rate * 0.8;
  int heart_rate_zone = target_heart_rate - heart_rate;

  // Beep if heart rate is outside of zone
  if (heart_rate < target_heart_rate) {
    beep(2);
  } else if (heart_rate > target_heart_rate) {
    beep(2);
  }

  // Calculate steps taken
  int steps_remaining = 1000 - steps_taken;

  // Beep if steps remaining are high
  if (steps_remaining > 500) {
    beep(2);
  }

  // Display mood
  switch (mood) {
    case 'A':
      printf("You're in a great mood!\n");
      break;
    case 'B':
      printf("You're a little down. :( \n");
      break;
    case 'C':
      printf("You're feeling stressed. 😥\n");
      break;
  }

  // Display summary
  printf("Summary:\n");
  printf("Heart Rate: %d\n", heart_rate);
  printf("Target Heart Rate: %d\n", target_heart_rate);
  printf("Steps Taken: %d\n", steps_taken);
  printf("Steps Remaining: %d\n", steps_remaining);
  printf("Mood: %c\n", mood);

  return 0;
}