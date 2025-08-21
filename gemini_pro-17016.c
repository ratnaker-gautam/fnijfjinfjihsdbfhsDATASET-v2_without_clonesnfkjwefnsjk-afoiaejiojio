//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
  printf("** Welcome to the Super Cool Process Viewer **\n");
  printf("Get ready for a mind-blowing tour of your system's processes!\n");

  char* psCommand = "ps -aux";

  // Execute the ps command to get process information
  FILE* psOutput = popen(psCommand, "r");
  if (psOutput == NULL) {
    printf("Error: Failed to execute the ps command.\n");
    return 1;
  }

  // Read the ps output line by line
  char line[1024];
  int count = 1;
  while (fgets(line, sizeof(line), psOutput)) {
    // Skip the header line
    if (count == 1) {
      count++;
      continue;
    }

    // Parse the line and print the process information
    printf("** Process %d **\n", count++);
    printf("User: %s\n", strtok(line, " "));
    printf("PID: %s\n", strtok(NULL, " "));
    printf("CPU %: %s\n", strtok(NULL, " "));
    printf("MEM %: %s\n", strtok(NULL, " "));
    printf("VSZ: %s\n", strtok(NULL, " "));
    printf("RSS: %s\n", strtok(NULL, " "));
    printf("TTY: %s\n", strtok(NULL, " "));
    printf("STAT: %s\n", strtok(NULL, " "));
    printf("START: %s\n", strtok(NULL, " "));
    printf("TIME: %s\n", strtok(NULL, " "));
    printf("COMMAND: %s\n", strtok(NULL, " "));
    printf("\n");
  }

  // Close the ps output stream
  pclose(psOutput);

  printf("** That's all folks! **\n");
  printf("Hope you enjoyed this thrilling adventure into the world of processes.\n");

  return 0;
}