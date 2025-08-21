//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
  // Let's peek into the secret world of processes!
  printf("Welcome to the Process Peephole Show!\n");

  // Grab a list of all the processes running on this fine machine.
  FILE *procFile = fopen("/proc", "r");
  if (procFile == NULL) {
    // Oops, something went wrong!
    printf("Oh no! The Process Peephole is broken!\n");
    return 1;
  }

  // Get ready for some serious process snooping!
  printf("Prepare yourself for the greatest show on earth!\n");

  // Loop through each process and let's get to know them better.
  char line[256];
  int pid, state;
  while (fgets(line, sizeof(line), procFile) != NULL) {
    // Get the process ID and state.
    sscanf(line, "%d %*s %c", &pid, &state);

    // Translate the state into something we can understand.
    char *stateStr;
    switch (state) {
      case 'R':
        stateStr = "Running";
        break;
      case 'S':
        stateStr = "Sleeping";
        break;
      case 'D':
        stateStr = "Disk sleep";
        break;
      case 'Z':
        stateStr = "Zombie";
        break;
      default:
        stateStr = "Unknown";
    }

    // Introduce the process with a flourish!
    printf("Ladies and gentlemen, meet process %d!\n", pid);
    printf("State: %s\n", stateStr);

    // Check if the process is up to no good!
    if (state == 'Z') {
      printf("Oh my! This process is a zombie! Better call an exorcist!\n");
    }
  }

  // Close the Process Peephole and bid farewell to our new process friends.
  fclose(procFile);
  printf("Thank you for visiting the Process Peephole Show! Come again soon!\n");

  return 0;
}