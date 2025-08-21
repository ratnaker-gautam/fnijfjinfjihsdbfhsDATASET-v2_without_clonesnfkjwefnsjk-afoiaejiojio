//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_CONTENT 1024

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_CONTENT];
    int is_used;
} File;

File file_system[MAX_FILES];

// Function to initialize the file system
void init_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_used = 0; // Mark files as unused
    }
}

// Function to create a file
void create_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_used) {
            strcpy(file_system[i].name, name);
            file_system[i].is_used = 1;
            printf("File '%s' created successfully.\n", name);
            return;
        }
    }
    printf("Error: File system is full, cannot create file '%s'.\n", name);
}

// Function to write to a file
void write_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            strncpy(file_system[i].content, content, MAX_FILE_CONTENT - 1);
            file_system[i].content[MAX_FILE_CONTENT - 1] = '\0'; // Ensure null termination
            printf("Content written to file '%s'.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

// Function to read from a file
void read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            printf("Content of file '%s':\n%s\n", name, file_system[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

// Function to delete a file
void delete_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_used = 0; // Mark as unused
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

// Function to list files in the file system
void list_files() {
    printf("Files in the file system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used) {
            printf("- %s\n", file_system[i].name);
        }
    }
}

int main() {
    init_file_system();
    char command[256];
    char arg1[MAX_FILE_NAME];
    char arg2[MAX_FILE_CONTENT];

    while (1) {
        printf("Enter command (create, write, read, delete, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character

        if (strcmp(command, "create") == 0) {
            printf("Enter file name: ");
            fgets(arg1, sizeof(arg1), stdin);
            arg1[strcspn(arg1, "\n")] = 0; // Remove the newline character
            create_file(arg1);
        } else if (strcmp(command, "write") == 0) {
            printf("Enter file name: ");
            fgets(arg1, sizeof(arg1), stdin);
            arg1[strcspn(arg1, "\n")] = 0; // Remove the newline character
            printf("Enter content: ");
            fgets(arg2, sizeof(arg2), stdin);
            arg2[strcspn(arg2, "\n")] = 0; // Remove the newline character
            write_file(arg1, arg2);
        } else if (strcmp(command, "read") == 0) {
            printf("Enter file name: ");
            fgets(arg1, sizeof(arg1), stdin);
            arg1[strcspn(arg1, "\n")] = 0; // Remove the newline character
            read_file(arg1);
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter file name: ");
            fgets(arg1, sizeof(arg1), stdin);
            arg1[strcspn(arg1, "\n")] = 0; // Remove the newline character
            delete_file(arg1);
        } else if (strcmp(command, "list") == 0) {
            list_files();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the file system simulation.\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}