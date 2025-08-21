//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of files and the maximum size of each file
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

// Define the file system structure
typedef struct {
  char name[32];
  int size;
  char data[MAX_FILE_SIZE];
} file_t;

// Define the file system
file_t files[MAX_FILES];

// Define the current directory
char cwd[32] = "/";

// Define the command-line arguments
char *args[8];

// Main function
int main() {
  // Initialize the file system
  for (int i = 0; i < MAX_FILES; i++) {
    files[i].name[0] = '\0';
    files[i].size = 0;
    files[i].data[0] = '\0';
  }

  // Print the welcome message
  printf("Welcome to the post-apocalyptic file system!\n");

  // Main loop
  while (1) {
    // Prompt the user for a command
    printf("> ");

    // Get the command-line arguments
    char line[128];
    fgets(line, sizeof(line), stdin);
    int argc = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
      args[argc++] = token;
      token = strtok(NULL, " ");
    }

    // Execute the command
    if (strcmp(args[0], "ls") == 0) {
      // List the files in the current directory
      for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].name[0] != '\0') {
          printf("%s\n", files[i].name);
        }
      }
    } else if (strcmp(args[0], "cd") == 0) {
      // Change the current directory
      if (argc < 2) {
        printf("Usage: cd <directory>\n");
      } else {
        strcpy(cwd, args[1]);
      }
    } else if (strcmp(args[0], "mkdir") == 0) {
      // Create a new directory
      if (argc < 2) {
        printf("Usage: mkdir <directory>\n");
      } else {
        // Find an empty file slot
        int i;
        for (i = 0; i < MAX_FILES; i++) {
          if (files[i].name[0] == '\0') {
            break;
          }
        }

        // Create the new directory
        if (i < MAX_FILES) {
          strcpy(files[i].name, args[1]);
          files[i].size = 0;
          files[i].data[0] = '\0';
        } else {
          printf("Error: Too many files open\n");
        }
      }
    } else if (strcmp(args[0], "touch") == 0) {
      // Create a new file
      if (argc < 2) {
        printf("Usage: touch <file>\n");
      } else {
        // Find an empty file slot
        int i;
        for (i = 0; i < MAX_FILES; i++) {
          if (files[i].name[0] == '\0') {
            break;
          }
        }

        // Create the new file
        if (i < MAX_FILES) {
          strcpy(files[i].name, args[1]);
          files[i].size = 0;
          files[i].data[0] = '\0';
        } else {
          printf("Error: Too many files open\n");
        }
      }
    } else if (strcmp(args[0], "cat") == 0) {
      // Concatenate files and print on the standard output.
      if (argc < 2) {
        printf("Usage: cat <file>\n");
      } else {
        // Find the file
        int i;
        for (i = 0; i < MAX_FILES; i++) {
          if (strcmp(files[i].name, args[1]) == 0) {
            break;
          }
        }

        // Print the file
        if (i < MAX_FILES) {
          printf("%s\n", files[i].data);
        } else {
          printf("Error: File not found\n");
        }
      }
    } else if (strcmp(args[0], "echo") == 0) {
      // Write the arguments given to the echo command in a file.
      if (argc < 3) {
        printf("Usage: echo <string> <file>\n");
      } else {
        // Find the file
        int i;
        for (i = 0; i < MAX_FILES; i++) {
          if (strcmp(files[i].name, args[2]) == 0) {
            break;
          }
        }

        // Write the string to the file
        if (i < MAX_FILES) {
          strcpy(files[i].data, args[1]);
          files[i].size = strlen(args[1]);
        } else {
          printf("Error: File not found\n");
        }
      }
    } else if (strcmp(args[0], "exit") == 0) {
      // Exit the program
      break;
    } else {
      // Unknown command
      printf("Error: Unknown command\n");
    }
  }

  return 0;
}