//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: calm
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Define some constants and variables
#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 64
#define PAUSE_MS 500

// Function to run a command and print the output
void run_command(char *command) {
  // Create a new process and redirect the output to /dev/null
  pid_t pid = fork();
  if (pid == 0) {
    // In the child process, execute the command and print the output
    printf("Running command: %s\n", command);
    system(command);
  } else {
    // In the parent process, wait for the child to finish
    wait(NULL);
  }
}

// Function to print a message and pause for a bit
void print_message(char *message) {
  printf("%s\n", message);
  usleep(PAUSE_MS * 1000);
}

int main() {
  // Print a welcome message
  print_message("Welcome to the system administration utility!");

  // Prompt the user for a command
  char command[MAX_CMD_LENGTH];
  printf("Enter a command: ");
  fgets(command, MAX_CMD_LENGTH, stdin);

  // Run the command and print the output
  run_command(command);

  // Print a message and pause for a bit
  print_message("Press Enter to continue...");
  usleep(PAUSE_MS * 1000);

  // Repeat the process until the user quits
  while (1) {
    // Prompt the user for another command
    printf("Enter another command: ");
    fgets(command, MAX_CMD_LENGTH, stdin);

    // Run the command and print the output
    run_command(command);

    // Print a message and pause for a bit
    print_message("Press Enter to continue...");
    usleep(PAUSE_MS * 1000);
  }

  return 0;
}