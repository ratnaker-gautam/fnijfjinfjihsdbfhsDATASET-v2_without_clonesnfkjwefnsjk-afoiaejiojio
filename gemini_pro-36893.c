//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file
#define MAX_FILESIZE 1024

// Define the maximum number of files
#define MAX_FILES 10

// Define the file system structure
typedef struct {
    char name[256];
    int size;
    char data[MAX_FILESIZE];
} File;

// Define the file system
File files[MAX_FILES];

// Define the current directory
char cwd[256];

// Main function
int main() {
    // Initialize the file system
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(files[i].name, "");
        files[i].size = 0;
        strcpy(files[i].data, "");
    }

    // Set the current directory to the root directory
    strcpy(cwd, "/");

    // Main loop
    while (1) {
        // Print the command prompt
        printf("%s> ", cwd);

        // Get the command from the user
        char command[256];
        fgets(command, 256, stdin);

        // Parse the command
        char *args[10];
        int num_args = 0;
        char *token = strtok(command, " ");
        while (token != NULL) {
            args[num_args] = token;
            num_args++;
            token = strtok(NULL, " ");
        }

        // Execute the command
        if (strcmp(args[0], "ls") == 0) {
            // List the files in the current directory
            for (int i = 0; i < MAX_FILES; i++) {
                if (strlen(files[i].name) > 0) {
                    printf("%s\n", files[i].name);
                }
            }
        } else if (strcmp(args[0], "cd") == 0) {
            // Change the current directory
            if (num_args < 2) {
                printf("Error: no directory specified\n");
            } else {
                strcpy(cwd, args[1]);
            }
        } else if (strcmp(args[0], "mkdir") == 0) {
            // Create a new directory
            if (num_args < 2) {
                printf("Error: no directory name specified\n");
            } else {
                // Find an empty slot in the file system
                int slot = -1;
                for (int i = 0; i < MAX_FILES; i++) {
                    if (strlen(files[i].name) == 0) {
                        slot = i;
                        break;
                    }
                }

                // If there is no empty slot, print an error message
                if (slot == -1) {
                    printf("Error: file system is full\n");
                } else {
                    // Create the new directory
                    strcpy(files[slot].name, args[1]);
                    files[slot].size = 0;
                    strcpy(files[slot].data, "");
                }
            }
        } else if (strcmp(args[0], "touch") == 0) {
            // Create a new file
            if (num_args < 2) {
                printf("Error: no file name specified\n");
            } else {
                // Find an empty slot in the file system
                int slot = -1;
                for (int i = 0; i < MAX_FILES; i++) {
                    if (strlen(files[i].name) == 0) {
                        slot = i;
                        break;
                    }
                }

                // If there is no empty slot, print an error message
                if (slot == -1) {
                    printf("Error: file system is full\n");
                } else {
                    // Create the new file
                    strcpy(files[slot].name, args[1]);
                    files[slot].size = 0;
                    strcpy(files[slot].data, "");
                }
            }
        } else if (strcmp(args[0], "write") == 0) {
            // Write data to a file
            if (num_args < 3) {
                printf("Error: no file name or data specified\n");
            } else {
                // Find the file
                int slot = -1;
                for (int i = 0; i < MAX_FILES; i++) {
                    if (strcmp(files[i].name, args[1]) == 0) {
                        slot = i;
                        break;
                    }
                }

                // If the file does not exist, print an error message
                if (slot == -1) {
                    printf("Error: file not found\n");
                } else {
                    // Write the data to the file
                    strcpy(files[slot].data, args[2]);
                    files[slot].size = strlen(args[2]);
                }
            }
        } else if (strcmp(args[0], "read") == 0) {
            // Read data from a file
            if (num_args < 2) {
                printf("Error: no file name specified\n");
            } else {
                // Find the file
                int slot = -1;
                for (int i = 0; i < MAX_FILES; i++) {
                    if (strcmp(files[i].name, args[1]) == 0) {
                        slot = i;
                        break;
                    }
                }

                // If the file does not exist, print an error message
                if (slot == -1) {
                    printf("Error: file not found\n");
                } else {
                    // Read the data from the file
                    printf("%s\n", files[slot].data);
                }
            }
        } else if (strcmp(args[0], "exit") == 0) {
            // Exit the program
            break;
        } else {
            // Print an error message
            printf("Error: unknown command\n");
        }
    }

    return 0;
}