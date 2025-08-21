//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple file system simulator
// This program simulates a file system with a single directory and a few files.
// The user can create, delete, and list files, as well as read and write to them.
#define MAX_FILES 10
#define MAX_FILE_SIZE 1024

// A file system entry
typedef struct {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} file_entry;

// The file system
file_entry files[MAX_FILES];

// The current directory
int current_directory = 0;

// The command line
char command[1024];

// The main function
int main() {
    // Initialize the file system
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].name[0] = '\0';
        files[i].size = 0;
        memset(files[i].data, 0, MAX_FILE_SIZE);
    }

    // Print the welcome message
    printf("Welcome to the file system simulator!\n");

    // Loop until the user quits
    while (1) {
        // Get the command from the user
        printf("> ");
        gets(command);

        // Parse the command
        char *tokens[10];
        int num_tokens = 0;
        char *token = strtok(command, " ");
        while (token != NULL) {
            tokens[num_tokens++] = token;
            token = strtok(NULL, " ");
        }

        // Execute the command
        if (strcmp(tokens[0], "create") == 0) {
            // Create a new file
            if (num_tokens < 2) {
                printf("Usage: create <file name>\n");
            } else {
                int i;
                for (i = 0; i < MAX_FILES; i++) {
                    if (files[i].name[0] == '\0') {
                        strcpy(files[i].name, tokens[1]);
                        files[i].size = 0;
                        break;
                    }
                }
                if (i == MAX_FILES) {
                    printf("Error: No more files can be created.\n");
                }
            }
        } else if (strcmp(tokens[0], "delete") == 0) {
            // Delete a file
            if (num_tokens < 2) {
                printf("Usage: delete <file name>\n");
            } else {
                int i;
                for (i = 0; i < MAX_FILES; i++) {
                    if (strcmp(files[i].name, tokens[1]) == 0) {
                        files[i].name[0] = '\0';
                        files[i].size = 0;
                        memset(files[i].data, 0, MAX_FILE_SIZE);
                        break;
                    }
                }
                if (i == MAX_FILES) {
                    printf("Error: File not found.\n");
                }
            }
        } else if (strcmp(tokens[0], "list") == 0) {
            // List the files in the current directory
            for (int i = 0; i < MAX_FILES; i++) {
                if (files[i].name[0] != '\0') {
                    printf("%s\n", files[i].name);
                }
            }
        } else if (strcmp(tokens[0], "read") == 0) {
            // Read from a file
            if (num_tokens < 2) {
                printf("Usage: read <file name>\n");
            } else {
                int i;
                for (i = 0; i < MAX_FILES; i++) {
                    if (strcmp(files[i].name, tokens[1]) == 0) {
                        printf("%s\n", files[i].data);
                        break;
                    }
                }
                if (i == MAX_FILES) {
                    printf("Error: File not found.\n");
                }
            }
        } else if (strcmp(tokens[0], "write") == 0) {
            // Write to a file
            if (num_tokens < 3) {
                printf("Usage: write <file name> <data>\n");
            } else {
                int i;
                for (i = 0; i < MAX_FILES; i++) {
                    if (strcmp(files[i].name, tokens[1]) == 0) {
                        strcpy(files[i].data, tokens[2]);
                        files[i].size = strlen(tokens[2]);
                        break;
                    }
                }
                if (i == MAX_FILES) {
                    printf("Error: File not found.\n");
                }
            }
        } else if (strcmp(tokens[0], "quit") == 0) {
            // Quit the file system simulator
            break;
        } else {
            // Invalid command
            printf("Invalid command.\n");
        }
    }

    // Print the goodbye message
    printf("Goodbye!\n");

    return 0;
}