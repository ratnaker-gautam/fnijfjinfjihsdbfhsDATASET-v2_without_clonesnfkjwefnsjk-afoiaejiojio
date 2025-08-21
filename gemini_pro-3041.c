//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Elementary, my dear Watson!
int main() {
  // Gather evidence from the system
  FILE *ps = fopen("/proc/self/status", "r");
  if (ps == NULL) {
    perror("Elementary, my dear Watson!");
    return EXIT_FAILURE;
  }

  // Initialize the case file
  char *state = NULL;
  size_t state_len = 0;
  char *process_name = NULL;
  size_t process_name_len = 0;
  char *pid = NULL;
  size_t pid_len = 0;
  char *uid = NULL;
  size_t uid_len = 0;
  char *cmd = NULL;
  size_t cmd_len = 0;

  // Examine the system's innards
  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), ps)) {
    // State of affairs
    if (strstr(buffer, "State:") != NULL) {
      state = strstr(buffer, ":");
      state_len = strlen(state) - 1;
      state += 2;
      state[state_len - 1] = '\0';
    }
    // The culprit's true name
    else if (strstr(buffer, "Name:") != NULL) {
      process_name = strstr(buffer, ":");
      process_name_len = strlen(process_name) - 1;
      process_name += 6;
      process_name[process_name_len - 1] = '\0';
    }
    // The elusive identifier
    else if (strstr(buffer, "Pid:") != NULL) {
      pid = strstr(buffer, ":");
      pid_len = strlen(pid) - 1;
      pid += 5;
      pid[pid_len - 1] = '\0';
    }
    // The mastermind behind the scenes
    else if (strstr(buffer, "Uid:") != NULL) {
      uid = strstr(buffer, ":");
      uid_len = strlen(uid) - 1;
      uid += 5;
      uid[uid_len - 1] = '\0';
    }
    // The intricate web of actions
    else if (strstr(buffer, "Cmdline:") != NULL) {
      cmd = strstr(buffer, ":");
      cmd_len = strlen(cmd) - 1;
      cmd += 9;
      cmd[cmd_len - 1] = '\0';
    }
  }

  // Present the findings
  printf("Elementary, my dear Watson!\n");
  printf("------------------------------------\n");
  printf("State: %s\n", state);
  printf("Process Name: %s\n", process_name);
  printf("PID: %s\n", pid);
  printf("UID: %s\n", uid);
  printf("Command: %s\n", cmd);

  // Close the case file
  fclose(ps);
  return EXIT_SUCCESS;
}