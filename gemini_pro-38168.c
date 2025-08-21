//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files and the maximum file size
#define MAX_FILES 16
#define MAX_FILE_SIZE 1024

// Define the file system structure
typedef struct {
    char name[32];
    int size;
    char data[MAX_FILE_SIZE];
} file_t;

// Define the file system
file_t file_system[MAX_FILES];

// Initialize the file system
void init_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].size = 0;
    }
}

// Create a new file
int create_file(char *name) {
    // Check if the file already exists
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            return -1;
        }
    }

    // Find an empty slot in the file system
    int slot = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].size == 0) {
            slot = i;
            break;
        }
    }

    // If no empty slot is found, return an error
    if (slot == -1) {
        return -1;
    }

    // Create the new file
    strcpy(file_system[slot].name, name);
    file_system[slot].size = 0;

    return 0;
}

// Delete a file
int delete_file(char *name) {
    // Check if the file exists
    int slot = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            slot = i;
            break;
        }
    }

    // If the file does not exist, return an error
    if (slot == -1) {
        return -1;
    }

    // Delete the file
    file_system[slot].size = 0;

    return 0;
}

// Write to a file
int write_to_file(char *name, char *data, int size) {
    // Check if the file exists
    int slot = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            slot = i;
            break;
        }
    }

    // If the file does not exist, return an error
    if (slot == -1) {
        return -1;
    }

    // Check if the file is large enough to hold the data
    if (file_system[slot].size + size > MAX_FILE_SIZE) {
        return -1;
    }

    // Write the data to the file
    memcpy(file_system[slot].data + file_system[slot].size, data, size);
    file_system[slot].size += size;

    return 0;
}

// Read from a file
int read_from_file(char *name, char *data, int size) {
    // Check if the file exists
    int slot = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            slot = i;
            break;
        }
    }

    // If the file does not exist, return an error
    if (slot == -1) {
        return -1;
    }

    // Check if the file is large enough to hold the data
    if (file_system[slot].size < size) {
        return -1;
    }

    // Read the data from the file
    memcpy(data, file_system[slot].data, size);

    return 0;
}

// List the files in the file system
void list_files() {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].size > 0) {
            printf("%s\n", file_system[i].name);
        }
    }
}

// Print the help message
void print_help() {
    printf("Commands:\n");
    printf("  create <name>: Create a new file\n");
    printf("  delete <name>: Delete a file\n");
    printf("  write <name> <data>: Write data to a file\n");
    printf("  read <name> <size>: Read data from a file\n");
    printf("  ls: List the files in the file system\n");
    printf("  help: Print this help message\n");
    printf("  quit: Quit the program\n");
}

// Main function
int main() {
    // Initialize the file system
    init_file_system();

    // Print the help message
    print_help();

    // Run the command loop
    while (1) {
        // Get the command from the user
        char command[128];
        printf("> ");
        scanf("%s", command);

        // Parse the command
        if (strcmp(command, "create") == 0) {
            char name[32];
            scanf("%s", name);
            create_file(name);
        } else if (strcmp(command, "delete") == 0) {
            char name[32];
            scanf("%s", name);
            delete_file(name);
        } else if (strcmp(command, "write") == 0) {
            char name[32];
            char data[MAX_FILE_SIZE];
            int size;
            scanf("%s %s %d", name, data, &size);
            write_to_file(name, data, size);
        } else if (strcmp(command, "read") == 0) {
            char name[32];
            char data[MAX_FILE_SIZE];
            int size;
            scanf("%s %s %d", name, data, &size);
            read_from_file(name, data, size);
        } else if (strcmp(command, "ls") == 0) {
            list_files();
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}