//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_FILESIZE 1024

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_FILESIZE];
    int size;
    int is_used;
} File;

File filesystem[MAX_FILES];

void init_filesystem() {
    for (int i = 0; i < MAX_FILES; i++) {
        filesystem[i].is_used = 0;
    }
}

int create_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!filesystem[i].is_used) {
            strncpy(filesystem[i].name, name, MAX_FILENAME);
            filesystem[i].is_used = 1;
            filesystem[i].size = 0;
            return 1; // Success
        }
    }
    return 0; // Filesystem full
}

int write_file(const char *name, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used && strcmp(filesystem[i].name, name) == 0) {
            strncpy(filesystem[i].content, content, MAX_FILESIZE);
            filesystem[i].size = strlen(content);
            return 1; // Success
        }
    }
    return 0; // File not found
}

int read_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used && strcmp(filesystem[i].name, name) == 0) {
            printf("Content of file '%s': %s\n", name, filesystem[i].content);
            return 1; // Success
        }
    }
    return 0; // File not found
}

int delete_file(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used && strcmp(filesystem[i].name, name) == 0) {
            filesystem[i].is_used = 0;
            return 1; // Success
        }
    }
    return 0; // File not found
}

void list_files() {
    printf("\nList of files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (filesystem[i].is_used) {
            printf(" - %s (Size: %d bytes)\n", filesystem[i].name, filesystem[i].size);
        }
    }
}

int main() {
    int running = 1;
    char command[50];
    char filename[MAX_FILENAME];
    char content[MAX_FILESIZE];

    init_filesystem();

    printf("Welcome to Simple File System Simulation!\n");

    while (running) {
        printf("\nEnter a command (create, write, read, delete, list, exit): ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            if (create_file(filename)) {
                printf("File '%s' created successfully.\n", filename);
            } else {
                printf("Failed to create file. Filesystem might be full.\n");
            }
        } else if (strcmp(command, "write") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            printf("Enter content: ");
            scanf(" %[^\n]", content);  // Read string with spaces
            if (write_file(filename, content)) {
                printf("Written content to file '%s'.\n", filename);
            } else {
                printf("Failed to write to file. File not found.\n");
            }
        } else if (strcmp(command, "read") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            if (!read_file(filename)) {
                printf("Failed to read file. File not found.\n");
            }
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            if (delete_file(filename)) {
                printf("File '%s' deleted successfully.\n", filename);
            } else {
                printf("Failed to delete file. File not found.\n");
            }
        } else if (strcmp(command, "list") == 0) {
            list_files();
        } else if (strcmp(command, "exit") == 0) {
            running = 0;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    printf("Exiting the simulation. Goodbye!\n");
    return 0;
}