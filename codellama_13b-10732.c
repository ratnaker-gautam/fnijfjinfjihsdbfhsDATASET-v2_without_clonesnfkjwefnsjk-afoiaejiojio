//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: surrealist
// A surrealist system process viewer program
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

int main() {
  // Initialize random seed
  srand(time(NULL));

  // Declare variables
  int i, j, k;
  int num_processes = 10;
  int wait_time[num_processes];
  char process_name[num_processes][20];

  // Generate random process names
  for (i = 0; i < num_processes; i++) {
    for (j = 0; j < 20; j++) {
      process_name[i][j] = 'A' + rand() % 26;
    }
  }

  // Generate random wait times
  for (i = 0; i < num_processes; i++) {
    wait_time[i] = rand() % 10 + 1;
  }

  // Create processes
  for (i = 0; i < num_processes; i++) {
    switch (fork()) {
      case -1:
        printf("Error creating process %d\n", i);
        break;
      case 0:
        // Child process
        printf("Process %d (%s) started\n", i, process_name[i]);
        sleep(wait_time[i]);
        printf("Process %d (%s) finished\n", i, process_name[i]);
        exit(0);
      default:
        // Parent process
        printf("Created process %d (%s)\n", i, process_name[i]);
        break;
    }
  }

  // Wait for processes to finish
  for (i = 0; i < num_processes; i++) {
    wait(NULL);
  }

  return 0;
}