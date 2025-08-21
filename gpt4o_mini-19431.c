//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct File {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int is_empty;
} File;

typedef struct FileSystem {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_empty = 1; // Mark all files as empty
    }
}

void list_files(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the system.\n");
        return;
    }

    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        if (!fs->files[i].is_empty) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }

    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Error: File '%s' already exists.\n", name);
            return;
        }
    }

    strcpy(fs->files[fs->file_count].name, name);
    strcpy(fs->files[fs->file_count].content, content);
    fs->files[fs->file_count].is_empty = 0; // Mark file as not empty
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_empty) {
            printf("Content of '%s': %s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0 && !fs->files[i].is_empty) {
            fs->files[i].is_empty = 1; // Mark file as empty
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void execute_command(FileSystem *fs, const char *command) {
    char cmd[50], arg1[50], arg2[256];
    sscanf(command, "%s %s %[^\n]", cmd, arg1, arg2);

    if (strcmp(cmd, "create") == 0) {
        create_file(fs, arg1, arg2);
    } else if (strcmp(cmd, "list") == 0) {
        list_files(fs);
    } else if (strcmp(cmd, "read") == 0) {
        read_file(fs, arg1);
    } else if (strcmp(cmd, "delete") == 0) {
        delete_file(fs, arg1);
    } else {
        printf("Unknown command: %s\n", cmd);
    }
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    char command[300];
    printf("Welcome to the Simple File System Simulator!\n");
    printf("Commands:\n");
    printf("1. create <filename> <content>\n");
    printf("2. list\n");
    printf("3. read <filename>\n");
    printf("4. delete <filename>\n");
    printf("5. exit\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the file system simulator.\n");
            break;
        }
        
        execute_command(&fs, command);
    }

    return 0;
}