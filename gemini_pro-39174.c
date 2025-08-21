//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of files and directories
#define MAX_ENTRIES 100

// Define the maximum length of a file or directory name
#define MAX_NAME_LENGTH 32

// Define the block size
#define BLOCK_SIZE 512

// Define the number of blocks per file or directory
#define NUM_BLOCKS_PER_ENTRY 10

// Define the file system structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int size;
    int num_blocks;
    int blocks[NUM_BLOCKS_PER_ENTRY];
} entry_t;

// Define the file system
entry_t file_system[MAX_ENTRIES];

// Define the current directory
int current_directory = 0;

// Initialize the file system
void init_file_system() {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        file_system[i].name[0] = '\0';
        file_system[i].size = 0;
        file_system[i].num_blocks = 0;
        for (int j = 0; j < NUM_BLOCKS_PER_ENTRY; j++) {
            file_system[i].blocks[j] = -1;
        }
    }
}

// Create a new file
void create_file(char *name) {
    // Check if the file already exists
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }

    // Find an empty entry in the file system
    int entry = -1;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (file_system[i].name[0] == '\0') {
            entry = i;
            break;
        }
    }

    // If there are no empty entries, print an error message
    if (entry == -1) {
        printf("File system is full.\n");
        return;
    }

    // Create the file
    strcpy(file_system[entry].name, name);
    file_system[entry].size = 0;
    file_system[entry].num_blocks = 0;
    for (int i = 0; i < NUM_BLOCKS_PER_ENTRY; i++) {
        file_system[entry].blocks[i] = -1;
    }

    // Print a success message
    printf("File created.\n");
}

// Delete a file
void delete_file(char *name) {
    // Check if the file exists
    int entry = -1;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            entry = i;
            break;
        }
    }

    // If the file does not exist, print an error message
    if (entry == -1) {
        printf("File does not exist.\n");
        return;
    }

    // Delete the file
    file_system[entry].name[0] = '\0';
    file_system[entry].size = 0;
    file_system[entry].num_blocks = 0;
    for (int i = 0; i < NUM_BLOCKS_PER_ENTRY; i++) {
        file_system[entry].blocks[i] = -1;
    }

    // Print a success message
    printf("File deleted.\n");
}

// List the files in the current directory
void ls() {
    // Print the files in the current directory
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (file_system[i].name[0] != '\0') {
            printf("%s\n", file_system[i].name);
        }
    }
}

// Change the current directory
void cd(char *name) {
    // Check if the directory exists
    int entry = -1;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            entry = i;
            break;
        }
    }

    // If the directory does not exist, print an error message
    if (entry == -1) {
        printf("Directory does not exist.\n");
        return;
    }

    // Change the current directory
    current_directory = entry;

    // Print a success message
    printf("Directory changed.\n");
}

// Print the prompt
void prompt() {
    // Print the current directory
    printf("%s> ", file_system[current_directory].name);
}

// Main function
int main() {
    // Initialize the file system
    init_file_system();

    // Create some files and directories
    create_file("file1.txt");
    create_file("file2.txt");
    create_file("file3.txt");
    create_file("dir1");
    create_file("dir2");

    // Change the current directory to dir1
    cd("dir1");

    // Create some files and directories in dir1
    create_file("file4.txt");
    create_file("file5.txt");
    create_file("file6.txt");
    create_file("dir3");

    // Change the current directory to dir3
    cd("dir3");

    // Create some files and directories in dir3
    create_file("file7.txt");
    create_file("file8.txt");
    create_file("file9.txt");

    // Change the current directory to ..
    cd("..");

    // Change the current directory to ..
    cd("..");

    // List the files in the current directory
    ls();

    // Print the prompt
    prompt();

    // Get the user input
    char input[MAX_NAME_LENGTH];
    fgets(input, MAX_NAME_LENGTH, stdin);

    // Parse the user input
    char *command = strtok(input, " ");
    char *argument = strtok(NULL, " ");

    // Execute the command
    if (strcmp(command, "create_file") == 0) {
        create_file(argument);
    } else if (strcmp(command, "delete_file") == 0) {
        delete_file(argument);
    } else if (strcmp(command, "ls") == 0) {
        ls();
    } else if (strcmp(command, "cd") == 0) {
        cd(argument);
    } else if (strcmp(command, "exit") == 0) {
        return 0;
    } else {
        printf("Invalid command.\n");
    }

    // Print the prompt
    prompt();

    return 0;
}