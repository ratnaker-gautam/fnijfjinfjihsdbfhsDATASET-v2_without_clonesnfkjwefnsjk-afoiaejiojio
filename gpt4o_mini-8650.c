//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

// Function to read a line safely
char* safe_read_line(FILE *fp) {
    char *buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed for buffer\n");
        return NULL;
    }
    
    if (fgets(buffer, BUFFER_SIZE, fp) == NULL) {
        free(buffer);
        return NULL;
    }
        
    size_t len = strlen(buffer);
    
    // Remove newline character if present
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }

    return buffer;
}

// Function to process the input string
int process_command(const char* command) {
    if (strcmp(command, "exit") == 0) {
        return 1; // Signal to exit
    } else if (strncmp(command, "echo ", 5) == 0) {
        printf("%s\n", command + 5);
    } else {
        fprintf(stderr, "Unknown command: '%s'\n", command);
    }
    
    return 0; // No exit
}

// Main function
int main() {
    char *command;
    
    printf("Welcome to the simple command line interpreter!\n");
    printf("Type 'echo <message>' to display a message or 'exit' to quit.\n");
    
    while (1) {
        printf("> ");
        command = safe_read_line(stdin);
        
        if (command == NULL) {
            fprintf(stderr, "Error reading input, exiting...\n");
            break; // Exit on read failure
        }
        
        int result = process_command(command);
        free(command);
        
        if (result == 1) {
            break; // Exit on specific command
        }
    }

    printf("Exiting the command interpreter. Goodbye!\n");
    return 0;
}