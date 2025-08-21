//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the maximum length of a command line
#define MAX_LINE_LENGTH 1024

// Define the maximum number of arguments in a command line
#define MAX_ARGS 32

// Define the maximum number of commands in a command line
#define MAX_COMMANDS 32

// Define the maximum number of pipes in a command line
#define MAX_PIPES 32

// Define the structure of a command
typedef struct command {
  char *argv[MAX_ARGS];
  int argc;
  int in;
  int out;
} command;

// Define the structure of a command line
typedef struct commandline {
  command commands[MAX_COMMANDS];
  int num_commands;
  int num_pipes;
} commandline;

// Parse a command line into a command struct
int parse_command(char *line, command *cmd) {
  int argc = 0;
  char *argv[MAX_ARGS];
  char *token;

  // Tokenize the command line
  token = strtok(line, " ");
  while (token != NULL) {
    argv[argc++] = token;
    token = strtok(NULL, " ");
  }

  // Set the command's argc and argv
  cmd->argc = argc;
  memcpy(cmd->argv, argv, argc * sizeof(char *));

  // Set the command's in and out
  cmd->in = -1;
  cmd->out = -1;

  return 0;
}

// Parse a command line into a commandline struct
int parse_commandline(char *line, commandline *cmdline) {
  int num_commands = 0;
  int num_pipes = 0;
  char *token;

  // Tokenize the command line
  token = strtok(line, "|");
  while (token != NULL) {
    if (parse_command(token, &cmdline->commands[num_commands]) != 0) {
      return -1;
    }
    num_commands++;
    token = strtok(NULL, "|");
  }

  // Set the commandline's num_commands and num_pipes
  cmdline->num_commands = num_commands;
  cmdline->num_pipes = num_pipes;

  return 0;
}

// Execute a command
int execute_command(command *cmd) {
  // Fork a child process
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    return -1;
  }

  // If we are in the child process, execute the command
  if (pid == 0) {
    // Set the child process's stdin and stdout
    if (cmd->in != -1) {
      dup2(cmd->in, STDIN_FILENO);
      close(cmd->in);
    }
    if (cmd->out != -1) {
      dup2(cmd->out, STDOUT_FILENO);
      close(cmd->out);
    }

    // Execute the command
    execvp(cmd->argv[0], cmd->argv);

    // If we reach here, the command failed to execute
    perror("execvp");
    exit(1);
  }

  // If we are in the parent process, wait for the child process to finish
  else {
    int status;
    waitpid(pid, &status, 0);
    return status;
  }
}

// Execute a command line
int execute_commandline(commandline *cmdline) {
  int i;

  // Create a pipe for each command
  int pipes[cmdline->num_pipes][2];
  for (i = 0; i < cmdline->num_pipes; i++) {
    if (pipe(pipes[i]) == -1) {
      perror("pipe");
      return -1;
    }
  }

  // Execute each command
  for (i = 0; i < cmdline->num_commands; i++) {
    // Set the command's in and out
    if (i > 0) {
      cmdline->commands[i].in = pipes[i - 1][0];
    }
    if (i < cmdline->num_commands - 1) {
      cmdline->commands[i].out = pipes[i][1];
    }

    // Execute the command
    if (execute_command(&cmdline->commands[i]) != 0) {
      return -1;
    }
  }

  // Close the pipes
  for (i = 0; i < cmdline->num_pipes; i++) {
    close(pipes[i][0]);
    close(pipes[i][1]);
  }

  return 0;
}

// Main function
int main(int argc, char *argv[]) {
  char line[MAX_LINE_LENGTH];
  commandline cmdline;

  // Get the command line from the user
  printf("$ ");
  fgets(line, MAX_LINE_LENGTH, stdin);

  // Parse the command line
  if (parse_commandline(line, &cmdline) != 0) {
    fprintf(stderr, "Error: invalid command line\n");
    return 1;
  }

  // Execute the command line
  if (execute_commandline(&cmdline) != 0) {
    fprintf(stderr, "Error: unable to execute command line\n");
    return 1;
  }

  return 0;
}