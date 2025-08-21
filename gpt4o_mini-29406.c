//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to display a prompt to user
void show_prompt() {
    printf("\nShape Shifter Admin Terminal > ");
}

// Function to execute system commands
int execute_command(char *command) {
    printf("Executing command: %s\n", command);
    int status = system(command);
    if (status == -1) {
        perror("Command execution failed");
    }
    return status;
}

// Function to change user input to lowercase
void to_lowercase(char *input) {
    for (int i = 0; input[i]; i++) {
        input[i] = tolower(input[i]);
    }
}

// Function to trim newline character from a string
void trim_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

// Function to list files in the current directory
void list_files() {
    execute_command("ls -la");
}

// Function to create a new directory
void create_directory(char *dirname) {
    char command[256];
    snprintf(command, sizeof(command), "mkdir %s", dirname);
    execute_command(command);
}

// Function to delete a directory
void delete_directory(char *dirname) {
    char command[256];
    snprintf(command, sizeof(command), "rmdir %s", dirname);
    execute_command(command);
}

// Function to display the contents of a file
void display_file(char *filename) {
    char command[256];
    snprintf(command, sizeof(command), "cat %s", filename);
    execute_command(command);
}

// Shape-shifting menu for user interaction
void shape_shifter_menu() {
    char input[256];
    
    while (1) {
        show_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        trim_newline(input);
        to_lowercase(input);

        if (strcmp(input, "exit") == 0) {
            printf("Exiting Shape Shifter Admin Terminal. Goodbye!\n");
            break;
        } else if (strcmp(input, "list") == 0) {
            list_files();
        } else if (strncmp(input, "mkdir ", 6) == 0) {
            create_directory(input + 6);
        } else if (strncmp(input, "rmdir ", 6) == 0) {
            delete_directory(input + 6);
        } else if (strncmp(input, "cat ", 4) == 0) {
            display_file(input + 4);
        } else {
            printf("Unknown command: %s\n", input);
            printf("Available commands: list, mkdir <name>, rmdir <name>, cat <filename>, exit\n");
        }
    }
}

int main() {
    printf("Welcome to the Shape Shifter Admin Terminal.\n");
    printf("Type 'exit' to end the program.\n");
    shape_shifter_menu();
    return 0;
}