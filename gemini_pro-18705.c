//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Romeo and Juliet tasks
void romeo() {
  printf("Romeo:\n");
  printf("But soft! What light through yonder window breaks?\n");
  printf("It is the east, and Juliet is the sun.\n");
}

void juliet() {
  printf("Juliet:\n");
  printf("O Romeo, Romeo! Wherefore art thou Romeo?\n");
  printf("Deny thy father and refuse thy name;\n");
  printf("Or, if thou wilt not, be but sworn my love,\n");
  printf("And I'll no longer be a Capulet.\n");
}

// Define the task scheduler
void scheduler() {
  // Create a random number generator
  srand(time(NULL));

  // Run the Romeo and Juliet tasks in a loop
  while (1) {
    // Choose a random task to run
    int task = rand() % 2;

    // Run the chosen task
    if (task == 0) {
      romeo();
    } else {
      juliet();
    }

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }
}

// Main function
int main() {
  // Create a new thread to run the task scheduler
  pthread_t thread;
  pthread_create(&thread, NULL, scheduler, NULL);

  // Wait for the thread to finish
  pthread_join(thread, NULL);

  return 0;
}