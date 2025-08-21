//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Define some constants and variables
#define MAX_CMD_LENGTH 100
#define MAX_ARGS 5
#define PROMPT "O Great User, what would you like to do today? "

// Function to print a cheerful message
void print_message(const char* message) {
  printf("%s\n", message);
}

// Function to execute a command
int execute_command(const char* command) {
  // Create a new process and execute the command
  int pid = fork();
  if (pid == 0) {
    // In the child process, execute the command
    execv(command, (char* const[]){command, NULL});
    // If the command execution fails, print an error message
    perror("Oops, something went wrong!");
    exit(EXIT_FAILURE);
  } else {
    // In the parent process, wait for the command to finish
    wait(NULL);
    return EXIT_SUCCESS;
  }
}

int main() {
  // Print a cheerful message to greet the user
  print_message(PROMPT);

  // Loop until the user quits
  while (1) {
    // Print a list of available commands
    printf("Available commands:\n");
    printf(" 1. List all files in the current directory\n");
    printf(" 2. Create a new directory\n");
    printf(" 3. Delete a file\n");
    printf(" 4. Rename a file\n");
    printf(" 5. Make a directory\n");
    printf(" 6. Change the current directory\n");
    printf(" 7. Exit\n");

    // Get the user's input
    int input = getchar();

    // Check if the user entered a valid command
    if (input == '1' || input == '2' || input == '3' || input == '4' || input == '5' || input == '6' || input == '7') {
      // Execute the command
      execute_command(input == '1' ? "ls -l" : (input == '2' ? "mkdir" : (input == '3' ? "rm" : (input == '4' ? "mv" : (input == '5' ? "mkdir" : (input == '6' ? "cd" : "exit"))))));
    } else {
      // Print an error message if the user entered an invalid command
      printf("Invalid command! Try again.\n");
    }
  }

  return EXIT_SUCCESS;
}