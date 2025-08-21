//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 256

char shell_buffer[MAX_CMD_LEN];

void shell_init() {
  printf("Welcome to the Paranoiac Shell!\n");
  printf("Type 'help' for a list of commands.\n");
  printf("Enter your command: ");
  fflush(stdout);
  fgets(shell_buffer, MAX_CMD_LEN, stdin);
}

int main() {
  shell_init();

  while (1) {
    shell_init();

    // Check for "exit" command
    if (strcmp(shell_buffer, "exit") == 0) {
      exit(0);
    }

    // Check for "help" command
    else if (strcmp(shell_buffer, "help") == 0) {
      printf("Available commands:\n");
      printf("exit: Exit the shell\n");
      printf("help: Display this help message\n");
      printf("paranoia: Trigger a paranoid alert\n");
      printf("secret: Reveal a hidden secret\n");
    }

    // Check for "paranoia" command
    else if (strcmp(shell_buffer, "paranoia") == 0) {
      printf("Attention! Potential threat detected!\n");
      printf("Please be vigilant and review your surroundings.\n");
    }

    // Check for "secret" command
    else if (strcmp(shell_buffer, "secret") == 0) {
      printf("The answer is 42.\n");
    }

    // Otherwise, execute the command
    else {
      system(shell_buffer);
    }
  }
}